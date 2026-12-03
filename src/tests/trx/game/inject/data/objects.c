#include <harness/harness.h>

#include <trx/core/file.h>
#include <trx/game/inject.h>
#include <trx/game/inject/canonical.h>
#include <trx/game/inject/common.h>
#include <trx/game/inject/utils.h>
#include <trx/game/objects/common.h>

static void (*m_Handler)(const INJECTION_CONTEXT *, INJECTION_CHUNK) = nullptr;
static OBJECT m_Object = {};
static OBJECT_MESH m_Mesh = {};

static void M_Put(char **const at, const uint32_t value, const int32_t size)
{
    for (int32_t i = 0; i < size; i++) {
        *(*at)++ = (value >> (i * 8)) & 0xFF;
    }
}

static int32_t M_WriteObject(
    char *const out, const int16_t num_meshes, const uint32_t frame_ofs,
    const int16_t anim_idx)
{
    char *at = out;
    M_Put(&at, IDT_OBJECTS, 4);
    M_Put(&at, 1, 4);
    M_Put(&at, 22, 4);
    M_Put(&at, OBJ_TYPE_OBJECT, 4);
    M_Put(&at, 0, 4);
    M_Put(&at, num_meshes, 2);
    M_Put(&at, 5, 2);
    M_Put(&at, 8, 4);
    M_Put(&at, frame_ofs, 4);
    M_Put(&at, anim_idx, 2);
    return at - out;
}

static void M_Run(const char *const data, const int32_t size)
{
    TRX_FILE *const file = File_OpenBuffer(data, size);
    const INJECTION injection = { .fp = file, .trxi = true };
    const INJECTION_CONTEXT ctx = { .mode = INJECTION_MODE_FULL };
    m_Handler(
        &ctx,
        (INJECTION_CHUNK) {
            .injection = &injection,
            .type = ICT_OBJECT_DATA,
            .version = 1,
            .num_blocks = 1,
            .total_size = size,
        });
    CHECK_EQ_INT(File_BytesLeft(file), 0);
    File_Close(file);
}

void Inject_RegisterHandler(
    const INJECTION_CHUNK_TYPE type,
    void (*const handle_func)(const INJECTION_CONTEXT *, INJECTION_CHUNK))
{
    if (type == ICT_OBJECT_DATA) {
        m_Handler = handle_func;
    }
}

void Inject_Claim(const INJECT_CLAIM claim)
{
}

LEVEL_CONTEXT_INFO Inject_GetCachedInfo(void)
{
    return (LEVEL_CONTEXT_INFO) {};
}

INJECTION_OBJECT_INFO Inject_ReadObjectPtr(const INJECTION *const injection)
{
    return (INJECTION_OBJECT_INFO) {
        .type = File_ReadS32(injection->fp),
        .id = File_ReadS32(injection->fp),
    };
}

RESULT Inject_GetObject(
    const INJECTION_OBJECT_INFO obj_info, OBJECT **const out_obj)
{
    *out_obj = &m_Object;
    return OK;
}

uint16_t Inject_GetPaletteIndex(const uint16_t index)
{
    return index;
}

int32_t InjectCanonical_FrameOffset(const int32_t ordinal)
{
    return ordinal;
}

int32_t Object_GetStaticObjects3DCount(void)
{
    return 0;
}

STATIC_OBJECT_3D *Object_Get3DStatic(const int32_t static_id)
{
    return nullptr;
}

OBJECT_MESH *Object_GetMesh(const int32_t index)
{
    return &m_Mesh;
}

TEST(handler_is_registered)
{
    CHECK_NOT_NULL(m_Handler);
}

TEST(object_without_a_frame_offset_is_not_added_when_the_level_lacks_it)
{
    m_Object = (OBJECT) {};
    char data[64];
    const int32_t size = M_WriteObject(data, 3, 0xFFFFFFFF, -1);
    M_Run(data, size);
    CHECK(!m_Object.loaded);
}

TEST(object_without_a_frame_offset_swaps_the_meshes_the_level_has)
{
    m_Object = (OBJECT) {
        .loaded = true,
        .mesh_count = 2,
        .mesh_idx = 1,
        .anim_idx = 7,
        .frame_ofs = 40,
    };
    char data[64];
    const int32_t size = M_WriteObject(data, 3, 0xFFFFFFFF, -1);
    M_Run(data, size);
    CHECK(m_Object.loaded);
    CHECK_EQ_INT(m_Object.mesh_count, 3);
    CHECK_EQ_INT(m_Object.mesh_idx, 5);
    CHECK_EQ_INT(m_Object.anim_idx, 7);
    CHECK_EQ_INT(m_Object.frame_ofs, 40);
}

TEST(object_with_animations_is_added_when_the_level_lacks_it)
{
    m_Object = (OBJECT) {};
    char data[64];
    const int32_t size = M_WriteObject(data, 3, 12, 2);
    M_Run(data, size);
    CHECK(m_Object.loaded);
    CHECK_EQ_INT(m_Object.mesh_count, 3);
    CHECK_EQ_INT(m_Object.anim_idx, 2);
}
