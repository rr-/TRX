#include <harness/harness.h>

#include <trx/av/image.h>
#include <trx/core/memory.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/inject2/compile.h>

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define M_MAX_ROWS 4096

typedef struct {
    char name[64];
    int32_t slot;
} M_ROW;

typedef struct {
    int32_t count;
    M_ROW rows[M_MAX_ROWS];
} M_TABLE;

static const char *const m_CatalogFiles[CATALOG_CONTEXT_MAX] = {
    [CATALOG_OBJECTS] = "catalog_objects.csv",
    [CATALOG_MUSIC] = "catalog_music.csv",
    [CATALOG_SAMPLES] = "catalog_samples.csv",
    [CATALOG_LARA_STATES] = "catalog_lara_states.csv",
    [CATALOG_LARA_ANIMS] = "catalog_lara_anims.csv",
    [CATALOG_ITEM_ACTIONS] = "catalog_item_actions.csv",
};

static M_TABLE m_Tables[CATALOG_CONTEXT_MAX];

static char *M_Trim(char *text)
{
    while (*text == ' ' || *text == '\t') {
        text++;
    }
    size_t length = strlen(text);
    while (length > 0
           && (text[length - 1] == ' ' || text[length - 1] == '\r'
               || text[length - 1] == '\t')) {
        text[--length] = '\0';
    }
    return text;
}

// Loads the catalog of the game from the shipped CSV files, whose rows start
// with a slot and a name.
static void M_LoadCatalog(const int32_t game)
{
    for (int32_t context = 0; context < CATALOG_CONTEXT_MAX; context++) {
        M_TABLE *const table = &m_Tables[context];
        table->count = 0;
        if (m_CatalogFiles[context] == nullptr) {
            continue;
        }
        char path[512];
        snprintf(
            path, sizeof(path), "%s/games/tr%d/%s", TEST_SHIP_DIR, game,
            m_CatalogFiles[context]);
        FILE *const fp = fopen(path, "r");
        if (fp == nullptr) {
            continue;
        }
        char line[512];
        while (fgets(line, sizeof(line), fp) != nullptr
               && table->count < M_MAX_ROWS) {
            char *const comma = strchr(line, ',');
            if (line[0] == '#' || comma == nullptr) {
                continue;
            }
            *comma = '\0';
            char *const name = comma + 1;
            name[strcspn(name, ",\n")] = '\0';
            M_ROW *const row = &table->rows[table->count++];
            snprintf(row->name, sizeof(row->name), "%s", M_Trim(name));
            row->slot = atoi(M_Trim(line));
        }
        fclose(fp);
    }
}

uint64_t Inject2_Compile_GetSourceHash(void)
{
    return 0;
}

// Reads the size from the header of a PNG file, and gives an image of that
// size with blank pixels.
RESULT Image_CreateFromMemory(
    const uint8_t *const data, const size_t size, IMAGE **const out_image)
{
    if (size < 24 || memcmp(data + 1, "PNG", 3) != 0) {
        return FAIL("not a PNG file");
    }
    IMAGE *const image = Memory_Alloc(sizeof(IMAGE));
    image->width =
        (data[16] << 24) | (data[17] << 16) | (data[18] << 8) | data[19];
    image->height =
        (data[20] << 24) | (data[21] << 16) | (data[22] << 8) | data[23];
    image->data = Memory_Alloc(
        sizeof(RGBA_8888) * (size_t)image->width * (size_t)image->height);
    *out_image = image;
    return OK;
}

void Image_Free(IMAGE *const image)
{
    Memory_Free(image->data);
    Memory_Free(image);
}

CATALOG_ID Catalog_KeyToID(
    const CATALOG_CONTEXT context, const char *const key,
    const CATALOG_ID fallback)
{
    const M_TABLE *const table = &m_Tables[context];
    for (int32_t i = 0; i < table->count; i++) {
        if (strcmp(table->rows[i].name, key) == 0) {
            return i;
        }
    }
    return fallback;
}

int32_t Catalog_IDToSlot(
    const CATALOG_CONTEXT context, const CATALOG_ID id, const int32_t fallback)
{
    const M_TABLE *const table = &m_Tables[context];
    return id >= 0 && id < table->count ? table->rows[id].slot : fallback;
}

TEST(compiles_every_shipped_mod_for_every_game)
{
    for (int32_t game = 1; game <= 4; game++) {
        M_LoadCatalog(game);
        DIR *const dir = opendir(TEST_SHIP_MODS_DIR);
        CHECK_NOT_NULL(dir);
        if (dir == nullptr) {
            return;
        }
        const struct dirent *entry;
        while ((entry = readdir(dir)) != nullptr) {
            char path[512];
            snprintf(
                path, sizeof(path), "%s/%s/mod.txt", TEST_SHIP_MODS_DIR,
                entry->d_name);
            struct stat st;
            if (entry->d_name[0] == '.' || stat(path, &st) != 0) {
                continue;
            }
            snprintf(
                path, sizeof(path), "%s/%s", TEST_SHIP_MODS_DIR, entry->d_name);
            INJECT2_PAYLOAD *payloads = nullptr;
            int32_t count = 0;
            char *error = nullptr;
            const RESULT result =
                Inject2_Compile(path, game, &payloads, &count, &error);
            if (IS_OK(result)) {
                Inject2_FreePayloads(payloads, count);
            } else {
                TEST_FAIL("tr%d: %s", game, error);
            }
            IGNORE(result);
            Memory_Free(error);
        }
        closedir(dir);
    }
}
