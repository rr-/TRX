#include <trx/core/file.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/game/inject.h>
#include <trx/game/objects.h>
#include <trx/game/output.h>

#include <string.h>

static void M_TextureEdits(
    const INJECTION_CONTEXT *const ctx, const INJECTION *const injection,
    const int32_t data_count)
{
    const LEVEL_CONTEXT_INFO *const level_info = Level_Context_GetInfo();
    for (int32_t i = 0; i < data_count; i++) {
        const uint16_t target_page = File_ReadU16(injection->fp);
        const uint8_t target_x = File_ReadU8(injection->fp);
        const uint8_t target_y = File_ReadU8(injection->fp);
        const uint16_t source_width = File_ReadU16(injection->fp);
        const uint16_t source_height = File_ReadU16(injection->fp);

        const int32_t size = source_width * source_height * sizeof(RGBA_8888);
        RGBA_8888 *source_img = Memory_Alloc(size);
        File_ReadData(injection->fp, source_img, size);

        if (target_page >= level_info->textures.page_count) {
            LOG_WARNING("Texture page %d is beyond level range", target_page);
            continue;
        }

        Inject_Claim((INJECT_CLAIM) {
            .type = INJECT_CLAIM_TEXTURE,
            .key = { target_page, target_x, target_y, source_width,
                     source_height },
        });
        RGBA_8888 *page =
            &level_info->textures.pages_32[target_page * TEXTURE_PAGE_SIZE];
        for (int32_t y = 0; y < source_height; y++) {
            for (int32_t x = 0; x < source_width; x++) {
                const int32_t target_pixel =
                    (y + target_y) * TEXTURE_PAGE_WIDTH + x + target_x;
                RGBA_8888 *const target_rgb = &page[target_pixel];
                *target_rgb = source_img[y * source_width + x];
            }
        }

        Memory_FreePointer(&source_img);
    }
}

static void M_SpriteEdits(
    const INJECTION_CONTEXT *const ctx, const INJECTION *const injection,
    const int32_t data_count)
{
    for (int32_t i = 0; i < data_count; i++) {
        const INJECTION_OBJECT_INFO obj_info = Inject_ReadObjectPtr(injection);
        int16_t x0 = File_ReadS16(injection->fp);
        int16_t y0 = File_ReadS16(injection->fp);
        int16_t x1 = File_ReadS16(injection->fp);
        int16_t y1 = File_ReadS16(injection->fp);

        OBJECT *obj;
        if (!SHOULD(
                Inject_GetObject(obj_info, &obj),
                "sprite bounds stay unchanged")) {
            continue;
        }
        if (!obj->loaded) {
            continue;
        }
        if (obj->mesh_idx < 0
            || obj->mesh_idx >= Output_GetSpriteTextureCount()) {
            LOG_WARNING(
                "Invalid sprite texture index %d for object %d", obj->mesh_idx,
                obj_info.id);
            continue;
        }
        SPRITE_TEXTURE *const sprite_texture =
            Output_GetSpriteTexture(obj->mesh_idx);
        sprite_texture->x0 = x0;
        sprite_texture->x1 = x1;
        sprite_texture->y0 = y0;
        sprite_texture->y1 = y1;
    }
}

static bool M_HasObjectTextures(
    const int16_t *const textures, const int32_t count)
{
    const int32_t object_count = Output_GetObjectTextureCount();
    for (int32_t i = 0; i < count; i++) {
        if (textures[i] < 0 || textures[i] >= object_count) {
            LOG_ERROR(
                "Animated texture %d is not one of the %d object textures",
                textures[i], object_count);
            return false;
        }
    }
    return true;
}

static void M_AnimTextureEdits(
    const INJECTION_CONTEXT *const ctx, const INJECTION *const injection,
    const int32_t data_count)
{
    for (int32_t i = 0; i < data_count; i++) {
        const int32_t range_idx = File_ReadS32(injection->fp);
        const int32_t num_textures = File_ReadS32(injection->fp);
        if (num_textures <= 0) {
            continue;
        }

        // The ranges of the level are not loaded while the stats are
        // counted.
        const size_t range_size = num_textures * sizeof(int16_t);
        ANIMATED_TEXTURE_RANGE *const range =
            ctx->mode == INJECTION_MODE_STATS || range_idx < 0
            ? nullptr
            : Output_GetAnimatedTextureRange(range_idx);
        if (range == nullptr) {
            if (ctx->mode != INJECTION_MODE_STATS) {
                LOG_WARNING("Animation range %d does not exist", range_idx);
            }
            File_Skip(injection->fp, range_size);
        } else if (range->num_textures == num_textures) {
            int16_t *textures = Memory_Alloc(range_size);
            File_ReadData(injection->fp, textures, range_size);
            if (M_HasObjectTextures(textures, num_textures)) {
                memcpy(range->textures, textures, range_size);
            }
            Memory_FreePointer(&textures);
        } else {
            LOG_WARNING(
                "Expected %d textures for animation range %d; got %d",
                range->num_textures, range_idx, num_textures);
            File_Skip(injection->fp, range_size);
        }
    }
}

// Add a range of textures for a face to cycle through. Move each texture into
// the space reserved for level textures.
static void M_AnimTextureAdds(
    const INJECTION_CONTEXT *const ctx, const INJECTION *const injection,
    const int32_t data_count)
{
    const LEVEL_CONTEXT_INFO cached_info = Inject_GetCachedInfo();
    for (int32_t i = 0; i < data_count; i++) {
        const int32_t num_textures = File_ReadS32(injection->fp);
        if (num_textures <= 0) {
            continue;
        }

        int16_t *const textures = Memory_Alloc(sizeof(int16_t) * num_textures);
        for (int32_t j = 0; j < num_textures; j++) {
            textures[j] =
                File_ReadS16(injection->fp) + cached_info.textures.object_count;
        }
        if (ctx->mode != INJECTION_MODE_STATS
            && M_HasObjectTextures(textures, num_textures)) {
            Output_AddAnimatedTextureRange((int16_t)num_textures, textures);
        }
        Memory_Free(textures);
    }
}

REGISTER_INJECT_EDITOR(IDT_TEXTURE_EDITS, M_TextureEdits)
REGISTER_INJECT_EDITOR(IDT_SPRITE_EDITS, M_SpriteEdits)
REGISTER_INJECT_EDITOR(IDT_ANIM_TEXTURES, M_AnimTextureEdits)
REGISTER_INJECT_EDITOR(IDT_ANIM_TEXTURE_ADDS, M_AnimTextureAdds)
