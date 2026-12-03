#include <harness/harness.h>

#include <trx/core/file.h>
#include <trx/core/memory.h>
#include <trx/core/subsystem.h>
#include <trx/game/inject/canonical.h>
#include <trx/game/level/context.h>
#include <trx/game/level/format/format.h>
#include <trx/game/level/sections/append.h>

#include <string.h>

// The anim frames of a mod in the pack arrive in the native layout of the
// game, and the frames of an injection embedded in a level file arrive as
// canonical records. Each test feeds one block and checks the native words
// that reach the level.

static LEVEL_FORMAT_LOADER m_Loader = {};
static LEVEL_CONTEXT m_Context = { .loader = &m_Loader };
static int16_t m_Words[64] = {};
static int32_t m_WordCount = -1;

static void M_Put16(char **const at, const uint16_t value)
{
    *(*at)++ = value & 0xFF;
    *(*at)++ = (value >> 8) & 0xFF;
}

static void M_Put32(char **const at, const uint32_t value)
{
    M_Put16(at, value & 0xFFFF);
    M_Put16(at, value >> 16);
}

static void M_Reset(const int32_t game_version)
{
    m_Loader.game_version = game_version;
    m_WordCount = -1;
    memset(m_Words, 0, sizeof(m_Words));
}

static int32_t M_Append(
    const char *const data, const int32_t size, const bool from_pack,
    const int32_t data_count)
{
    TRX_FILE *const file = File_OpenBuffer(data, size);
    const INJECTION injection = {
        .path = "test",
        .fp = file,
        .trxi = true,
        .from_pack = from_pack,
    };
    const int32_t word_count =
        InjectCanonical_AppendAnimFrames(&injection, 0, data_count, size);
    CHECK_EQ_INT(File_BytesLeft(file), 0);
    File_Close(file);
    return word_count;
}

// Two native frames of the later games: two words, then three words.
static int32_t M_PackedFrames(char *const out, const INJECT_FRAME_LAYOUT layout)
{
    char *at = out;
    M_Put32(&at, layout);
    M_Put32(&at, 2);
    M_Put32(&at, 0); // offsets
    M_Put32(&at, 4);
    M_Put32(&at, 1); // rotation counts
    M_Put32(&at, 2);
    for (int32_t i = 1; i <= 5; i++) {
        M_Put16(&at, i);
    }
    return at - out;
}

TEST(packed_frames_are_copied_as_they_are)
{
    M_Reset(3);
    char data[64];
    const int32_t size = M_PackedFrames(data, INJECT_FRAME_LAYOUT_TR2);

    CHECK_EQ_INT(M_Append(data, size, true, 2), 5);
    CHECK_EQ_INT(m_WordCount, 5);
    CHECK_EQ_INT(m_Words[0], 1);
    CHECK_EQ_INT(m_Words[4], 5);
    CHECK_EQ_INT(InjectCanonical_FrameOffset(1), 4);
}

TEST(packed_frames_for_another_layout_are_skipped)
{
    M_Reset(1);
    char data[64];
    const int32_t size = M_PackedFrames(data, INJECT_FRAME_LAYOUT_TR2);

    CHECK_EQ_INT(M_Append(data, size, true, 2), 0);
    CHECK_EQ_INT(m_WordCount, -1);
}

TEST(embedded_frames_are_transcoded)
{
    M_Reset(1);
    char data[64];
    char *at = data;
    for (int32_t i = 1; i <= 9; i++) {
        M_Put16(&at, i); // bounds and offset
    }
    M_Put16(&at, 1); // rotation count
    M_Put16(&at, 0x1000);
    M_Put16(&at, 0x2000);
    M_Put16(&at, 0x3000);
    const int32_t size = at - data;

    // TR1 keeps the rotation count and swaps the two words of the rotation.
    CHECK_EQ_INT(M_Append(data, size, false, 1), 9 + 1 + 2);
    CHECK_EQ_INT(m_WordCount, 12);
    CHECK_EQ_INT(m_Words[8], 9);
    CHECK_EQ_INT(m_Words[9], 1);
    CHECK_EQ_INT(m_Words[10], (((0x2000 >> 6) & 0x3F) << 10) | (0x3000 >> 6));
    CHECK_EQ_INT(m_Words[11], ((0x1000 >> 2) & 0x3FF0) | (0x2000 >> 12));
}

LEVEL_CONTEXT *Level_Context_Get(void)
{
    return &m_Context;
}

void Level_Section_AppendAnimFrames(
    const int32_t base_idx, const int32_t num_frames, TRX_FILE *const file)
{
    m_WordCount = num_frames;
    for (int32_t i = 0; i < num_frames; i++) {
        m_Words[base_idx + i] = File_ReadS16(file);
    }
}

void Level_Section_AppendAnims(
    const int32_t base_idx, const int32_t num_anims, TRX_FILE *const file)
{
}

void Level_Section_AppendObjectTextures(
    const int32_t base_idx, const int16_t base_page_idx,
    const int32_t num_textures, TRX_FILE *const file)
{
}

RESULT Level_Section_AppendObjectMeshes(
    const int32_t num_offsets, const int32_t *const offsets,
    TRX_FILE *const file)
{
    return OK;
}

void Subsystem_Register(SUBSYSTEM *const subsystem)
{
}
