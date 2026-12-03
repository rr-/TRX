#include <trx/game/level/dump.h>

#include <trx/core/memory.h>
#include <trx/game/anims.h>
#include <trx/game/camera/fixed.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/items.h>
#include <trx/game/level/identity.h>
#include <trx/game/objects.h>
#include <trx/game/output.h>
#include <trx/game/rooms.h>
#include <trx/game/sound/common.h>
#include <trx/version.h>

#include <stdint.h>
#include <stdio.h>

#define M_MAX_SLOT 1024

static const OBJECT *m_Owners[M_MAX_SLOT];

static uint64_t M_HashPixels(
    const int32_t page, const int32_t x0, const int32_t y0, const int32_t x1,
    const int32_t y1)
{
    uint64_t hash = 1469598103934665603ull;
    if (page < 0 || page >= Output_GetTexturePageCount()) {
        return hash;
    }
    const RGBA_8888 *const pixels = Output_GetTexturePage32(page);
    for (int32_t y = y0; y <= y1 && y < 256; y++) {
        for (int32_t x = x0; x <= x1 && x < 256; x++) {
            const RGBA_8888 p = pixels[y * 256 + x];
            const uint8_t bytes[4] = { p.r, p.g, p.b, p.a };
            for (int32_t i = 0; i < 4; i++) {
                hash = (hash ^ (p.a == 0 ? 0 : bytes[i])) * 1099511628211ull;
            }
        }
    }
    return hash;
}

static void M_PrintTexture(
    FILE *const fp, const int32_t texture_idx, const int32_t vertex_count)
{
    if (texture_idx < 0 || texture_idx >= Output_GetObjectTextureCount()) {
        fprintf(fp, " tex=invalid");
        return;
    }
    const OBJECT_TEXTURE *const tex = Output_GetObjectTexture(texture_idx);
    int32_t min_u = 65535;
    int32_t min_v = 65535;
    int32_t max_u = 0;
    int32_t max_v = 0;
    const int32_t uv_count =
        tex->uv_count < vertex_count ? tex->uv_count : vertex_count;
    for (int32_t i = 0; i < uv_count && i < 4; i++) {
        const int32_t u = tex->uv[i].u >> 8;
        const int32_t v = tex->uv[i].v >> 8;
        min_u = u < min_u ? u : min_u;
        min_v = v < min_v ? v : min_v;
        max_u = u > max_u ? u : max_u;
        max_v = v > max_v ? v : max_v;
    }
    fprintf(fp, " tex[draw=%d n=%d", tex->draw_type, uv_count);
    for (int32_t i = 0; i < uv_count && i < 4; i++) {
        fprintf(
            fp, " %d,%d", tex->uv[i].u - min_u * 256,
            tex->uv[i].v - min_v * 256);
    }
    fprintf(
        fp, " px=%016llx]",
        (unsigned long long)M_HashPixels(
            tex->tex_page, min_u, min_v, max_u, max_v));
}

static void M_PrintFace(
    FILE *const fp, const char *const kind, const FACE *face)
{
    fprintf(fp, "  %s", kind);
    for (int32_t i = 0; i < face->vertex_count; i++) {
        fprintf(fp, " %d", face->vertices[i]);
    }
    fprintf(
        fp, " eff=%d ds=%d refl=%d ps1=%d", face->effects, face->double_sided,
        face->enable_reflections, face->ps1_semi_transparent);
}

static void M_PrintFaces(
    FILE *const fp, const char *const kind, const FACE *const faces,
    const int32_t count, const bool textured)
{
    for (int32_t i = 0; i < count; i++) {
        M_PrintFace(fp, kind, &faces[i]);
        if (textured) {
            M_PrintTexture(fp, faces[i].texture_idx, faces[i].vertex_count);
        } else {
            const RGB_888 color = g_TRVersion == 1
                ? Output_GetPaletteColor8(faces[i].palette_idx)
                : Output_GetPaletteColor16(faces[i].palette_idx >> 8);
            fprintf(fp, " color=%d,%d,%d", color.r, color.g, color.b);
        }
        fputc('\n', fp);
    }
}

static void M_PrintMesh(
    FILE *const fp, const char *const owner, const int32_t i)
{
    const OBJECT_MESH *const mesh = Object_GetMesh(i);
    if (mesh == nullptr) {
        fprintf(fp, "mesh %s missing\n", owner);
        return;
    }
    fprintf(
        fp, "mesh %s center=%d,%d,%d radius=%d verts=%d lights=%d\n", owner,
        mesh->center.x, mesh->center.y, mesh->center.z, mesh->radius,
        mesh->num_vertices, mesh->num_lights);
    for (int32_t j = 0; j < mesh->num_vertices; j++) {
        fprintf(
            fp, "  v %d %d %d\n", mesh->vertices[j].x, mesh->vertices[j].y,
            mesh->vertices[j].z);
    }
    if (mesh->num_lights > 0) {
        for (int32_t j = 0; j < mesh->num_lights; j++) {
            fprintf(
                fp, "  n %d %d %d\n", mesh->lighting.normals[j].x,
                mesh->lighting.normals[j].y, mesh->lighting.normals[j].z);
        }
    } else {
        for (int32_t j = 0; j < -mesh->num_lights; j++) {
            fprintf(fp, "  l %d\n", mesh->lighting.lights[j]);
        }
    }
    M_PrintFaces(fp, "q", mesh->tex_face4s.data, mesh->tex_face4s.count, true);
    M_PrintFaces(fp, "t", mesh->tex_face3s.data, mesh->tex_face3s.count, true);
    M_PrintFaces(
        fp, "fq", mesh->flat_face4s.data, mesh->flat_face4s.count, false);
    M_PrintFaces(
        fp, "ft", mesh->flat_face3s.data, mesh->flat_face3s.count, false);
}

static void M_PrintAnimRef(FILE *const fp, const int32_t anim_num)
{
    for (int32_t slot = 0; slot < M_MAX_SLOT; slot++) {
        const OBJECT *const obj = m_Owners[slot];
        if (obj != nullptr && anim_num >= obj->anim_idx
            && anim_num < obj->anim_idx + obj->anim_count) {
            fprintf(fp, "%d.%d", slot, anim_num - obj->anim_idx);
            return;
        }
    }
    fprintf(fp, "?%d", anim_num);
}

static void M_PrintCommands(FILE *const fp, const ANIM *const anim)
{
    for (int32_t i = 0; i < anim->num_commands; i++) {
        const ANIM_COMMAND *const cmd = &anim->commands[i];
        fprintf(fp, "  cmd %d", cmd->type);
        switch (cmd->type) {
        case AC_MOVE_ORIGIN: {
            const XYZ_16 *const pos = cmd->data;
            fprintf(fp, " %d %d %d", pos->x, pos->y, pos->z);
            break;
        }
        case AC_JUMP_VELOCITY: {
            const ANIM_COMMAND_VELOCITY_DATA *const data = cmd->data;
            fprintf(fp, " %d %d", data->fall_speed, data->speed);
            break;
        }
        case AC_SOUND_FX:
        case AC_EFFECT: {
            const ANIM_COMMAND_EFFECT_DATA *const data = cmd->data;
            fprintf(
                fp, " frame=%d num=%d env=%d fx=%d", data->frame_num,
                data->effect_num, data->environment, data->fx_type);
            break;
        }
        default:
            break;
        }
        fputc('\n', fp);
    }
}

static void M_PrintAnim(
    FILE *const fp, const OBJECT *const obj, const int32_t slot,
    const int32_t local)
{
    const ANIM *const anim = Anim_GetAnim(obj->anim_idx + local);
    fprintf(
        fp,
        "anim %d.%d state=%d vel=%d acc=%d lvel=%d lacc=%d base=%d end=%d "
        "rate=%d jump=",
        slot, local, anim->current_anim_state, anim->velocity,
        anim->acceleration, anim->lateral_velocity, anim->lateral_acceleration,
        anim->frame_base, anim->frame_end, anim->interpolation);
    M_PrintAnimRef(fp, anim->jump_anim_num);
    fprintf(fp, ":%d\n", anim->jump_frame_num);

    for (int32_t i = 0; i < anim->num_changes; i++) {
        const ANIM_CHANGE *const change = Anim_GetChange(anim->change_idx + i);
        fprintf(fp, "  change goal=%d\n", change->goal_anim_state);
        for (int32_t j = 0; j < change->num_ranges; j++) {
            const ANIM_RANGE *const range =
                Anim_GetRange(change->range_idx + j);
            fprintf(
                fp, "    range %d %d -> ", range->start_frame,
                range->end_frame);
            M_PrintAnimRef(fp, range->link_anim_num);
            fprintf(fp, ":%d\n", range->link_frame_num);
        }
    }
    M_PrintCommands(fp, anim);

    if (anim->frame_ptr == nullptr || anim->interpolation == 0) {
        return;
    }
    const int32_t frames =
        (anim->frame_end - anim->frame_base) / anim->interpolation + 1;
    for (int32_t i = 0; i < frames && i < 4096; i++) {
        const ANIM_FRAME *const frame = &anim->frame_ptr[i];
        fprintf(
            fp,
            "  frame b=%d,%d,%d,%d,%d,%d o=%d,%d,%d r=", frame->bounds.min.x,
            frame->bounds.max.x, frame->bounds.min.y, frame->bounds.max.y,
            frame->bounds.min.z, frame->bounds.max.z, frame->offset.x,
            frame->offset.y, frame->offset.z);
        for (int32_t j = 0; frame->mesh_rots != nullptr && j < obj->mesh_count;
             j++) {
            fprintf(
                fp, "%d,%d,%d;", frame->mesh_rots[j].x, frame->mesh_rots[j].y,
                frame->mesh_rots[j].z);
        }
        fputc('\n', fp);
    }
}

static void M_PrintSprites(
    FILE *const fp, const char *const kind, const int32_t id,
    const int32_t first, const int32_t count)
{
    fprintf(fp, "sprites %s=%d count=%d\n", kind, id, count);
    for (int32_t i = 0; i < count; i++) {
        const SPRITE_TEXTURE *const s = Output_GetSpriteTexture(first + i);
        const int32_t x = s->offset & 0xFF;
        const int32_t y = s->offset >> 8;
        fprintf(
            fp, "  sprite w=%d h=%d box=%d,%d,%d,%d flags=%d px=%016llx\n",
            s->width, s->height, s->x0, s->y0, s->x1, s->y1, s->flags,
            (unsigned long long)M_HashPixels(
                s->tex_page, x, y, x + ((s->width + 255) >> 8) - 1,
                y + ((s->height + 255) >> 8) - 1));
    }
}

static void M_PrintObject(FILE *const fp, const int32_t slot, const OBJECT *obj)
{
    if (obj->mesh_count < 0) {
        M_PrintSprites(fp, "slot", slot, obj->mesh_idx, -obj->mesh_count);
        return;
    }
    fprintf(
        fp, "object slot=%d meshes=%d anims=%d\n", slot, obj->mesh_count,
        obj->anim_count);
    for (int32_t i = 0; i < obj->mesh_count; i++) {
        char owner[32];
        snprintf(owner, sizeof(owner), "%d.%d", slot, i);
        M_PrintMesh(fp, owner, obj->mesh_idx + i);
    }
    for (int32_t i = 0; i < obj->mesh_count - 1; i++) {
        const ANIM_BONE *const bone = Object_TryGetBone(obj, i);
        if (bone == nullptr) {
            continue;
        }
        fprintf(
            fp, "  bone %d pop=%d push=%d rot=%d,%d,%d pos=%d,%d,%d\n", i,
            bone->matrix_pop, bone->matrix_push, bone->rot.x, bone->rot.y,
            bone->rot.z, bone->pos.x, bone->pos.y, bone->pos.z);
    }
    for (int32_t i = 0; obj->anim_idx >= 0 && i < obj->anim_count; i++) {
        M_PrintAnim(fp, obj, slot, i);
    }
}

static void M_PrintItems(FILE *const fp)
{
    for (int32_t i = 0; i < Item_GetTotalCount(); i++) {
        const ITEM *const item = Item_Get(i);
        if (item->object_id == NO_OBJECT) {
            continue;
        }
        const char *const key =
            Catalog_IDToKey(CATALOG_OBJECTS, item->object_id);
        fprintf(
            fp, "item %d %s name=%s room=%d pos=%d,%d,%d angle=%d shade=%d", i,
            key != nullptr ? key : "?",
            item->name != nullptr ? item->name : "-", item->room_num,
            item->pos.x, item->pos.y, item->pos.z, item->rot.y,
            item->shade.value_1);
        fprintf(fp, " flags=0x%x\n", item->init_flags);
    }
}

static void M_PrintSurface(
    FILE *const fp, const char *const name, const SURFACE *const surface)
{
    fprintf(fp, " %s=%d:%d", name, (int32_t)surface->type, surface->height);
    if (surface->is_split) {
        fprintf(
            fp, ":split%d,%d,%d,%d,%d,%d,%d", (int32_t)surface->split.type,
            surface->split.tilts[0], surface->split.tilts[1],
            surface->split.tilts[2], surface->split.tilts[3], surface->split.h1,
            surface->split.h2);
    } else {
        fprintf(fp, ":tilt%d,%d", surface->tilt.x, surface->tilt.z);
    }
}

static void M_PrintRoomGeometry(FILE *const fp, const ROOM *const room)
{
    fprintf(
        fp,
        "  props ambient=%d rgb=%d,%d,%d light_mode=%d lights=%d flip=%d:%d "
        "alt=%d water=%d reverb=%d floor=%d ceiling=%d flags=%d%d%d%d%d%d%d%d%d"
        "\n",
        room->ambient, room->ambient_rgb.r, room->ambient_rgb.g,
        room->ambient_rgb.b, (int32_t)room->light_mode, room->num_lights,
        room->flipped_room, (int32_t)room->flip_status, room->alternate_group,
        room->water_scheme, room->reverb_info, room->min_floor,
        room->max_ceiling, room->flags.underwater, room->flags.outside,
        room->flags.wind, room->flags.inside, room->flags.dynamic_lit,
        room->flags.swamp, room->flags.damaging, room->flags.cold,
        room->flags.no_lens_flare);
    for (int32_t i = 0; i < room->mesh.num_vertices; i++) {
        const ROOM_VERTEX *const v = &room->mesh.vertices[i];
        fprintf(
            fp, "  rv %d,%d,%d col=%d,%d,%d,%d base=%d table=%d fl=%d%d%d\n",
            v->pos.x, v->pos.y, v->pos.z, v->color.r, v->color.g, v->color.b,
            v->color.a, v->light_base, v->light_table_value,
            v->flags.disable_wibble, v->flags.move, v->flags.glow);
    }
    M_PrintFaces(
        fp, "rq", room->mesh.face4s.data, room->mesh.face4s.count, true);
    M_PrintFaces(
        fp, "rt", room->mesh.face3s.data, room->mesh.face3s.count, true);
    for (int32_t i = 0; i < room->mesh.sprites.count; i++) {
        fprintf(
            fp, "  rs vertex=%d texture=%d\n",
            room->mesh.sprites.data[i].vertex,
            room->mesh.sprites.data[i].texture);
    }
    for (int32_t i = 0; i < room->num_static_meshes; i++) {
        const STATIC_MESH *const s = &room->static_meshes[i];
        fprintf(
            fp, "  static %d pos=%d,%d,%d rot=%d draw=%d room=%d shade=%d,%d\n",
            s->static_num, s->pos.x, s->pos.y, s->pos.z, s->rot.y, s->draw_num,
            s->room_num, s->shade.value_1, s->shade.value_2);
    }
    for (int32_t i = 0; i < room->num_lights; i++) {
        const LIGHT *const l = &room->lights[i];
        fprintf(
            fp, "  light %d,%d,%d type=%d col=%d,%d,%d\n", l->pos.x, l->pos.y,
            l->pos.z, (int32_t)l->type, l->color.r, l->color.g, l->color.b);
    }
    if (room->portals != nullptr) {
        for (int32_t i = 0; i < room->portals->count; i++) {
            const PORTAL *const p = &room->portals->portal[i];
            fprintf(
                fp, "  portal room=%d normal=%d,%d,%d", p->room_num,
                p->normal.x, p->normal.y, p->normal.z);
            for (int32_t j = 0; j < 4; j++) {
                fprintf(
                    fp, " %d,%d,%d", p->vertex[j].x, p->vertex[j].y,
                    p->vertex[j].z);
            }
            fputc('\n', fp);
        }
    }
}

static void M_PrintCameras(FILE *const fp)
{
    for (int32_t i = 0; i < Camera_GetFixedObjectCount(); i++) {
        const OBJECT_VECTOR *const cam = Camera_GetFixedObject(i);
        fprintf(
            fp, "camera %d pos=%d,%d,%d data=%d flags=%d\n", i, cam->x, cam->y,
            cam->z, cam->data, cam->flags);
    }
}

static void M_PrintTriggers(FILE *const fp)
{
    for (int32_t i = 0; i < Room_GetCount(); i++) {
        const ROOM *const room = Room_Get(i);
        fprintf(
            fp, "room %d pos=%d,%d,%d size=%d,%d\n", i, room->pos.x,
            room->pos.y, room->pos.z, room->size.x, room->size.z);
        M_PrintRoomGeometry(fp, room);
        for (int32_t z = 0; z < room->size.z; z++) {
            for (int32_t x = 0; x < room->size.x; x++) {
                const SECTOR *const sector = Room_GetUnitSector(room, x, z);
                fprintf(
                    fp,
                    "  sector %d,%d idx=%d box=%d death=%d ladder=%d cart=%d "
                    "portal=%d,%d,%d fx=%d stopper=%d beetle=%d",
                    x, z, sector->idx, sector->box, sector->is_death_sector,
                    (int32_t)sector->ladder, (int32_t)sector->mine_cart_type,
                    sector->portal_room.pit, sector->portal_room.sky,
                    sector->portal_room.wall, sector->fx, sector->stopper,
                    sector->is_beetle_entry_point);
                M_PrintSurface(fp, "floor", &sector->floor);
                M_PrintSurface(fp, "ceiling", &sector->ceiling);
                fputc('\n', fp);
                const TRIGGER *const trigger =
                    Room_GetUnitSector(room, x, z)->trigger;
                if (trigger == nullptr) {
                    continue;
                }
                fprintf(
                    fp,
                    "  trigger %d,%d type=%d timer=%d mask=0x%x one_shot=%d", x,
                    z, trigger->type, trigger->timer, trigger->mask,
                    trigger->one_shot);
                for (const TRIGGER_CMD *cmd = trigger->command; cmd != nullptr;
                     cmd = cmd->next_cmd) {
                    int32_t param = 0;
                    if (cmd->type == TO_CAMERA) {
                        param = ((const TRIGGER_CAMERA_DATA *)cmd->parameter)
                                    ->camera_num;
                    } else if (cmd->type == TO_FLYBY) {
                        param = ((const TRIGGER_FLYBY_DATA *)cmd->parameter)
                                    ->sequence_num;
                    } else {
                        param = (int32_t)(intptr_t)cmd->parameter;
                    }
                    fprintf(fp, " cmd=%d:%d", cmd->type, param);
                }
                fputc('\n', fp);
            }
        }
    }
}

void Level_Dump(const char *const path)
{
    FILE *const fp = fopen(path, "w");
    if (fp == nullptr) {
        return;
    }

    fprintf(
        fp, "structure_hash 0x%016llx\n",
        (unsigned long long)Level_Identity_GetHash());
    M_PrintItems(fp);
    M_PrintCameras(fp);
    M_PrintTriggers(fp);

    for (int32_t slot = 0; slot < M_MAX_SLOT; slot++) {
        const OBJECT *const obj = Object_GetBySlot(slot);
        m_Owners[slot] = obj != nullptr && obj->loaded && obj->mesh_count >= 0
            ? obj
            : nullptr;
    }
    for (int32_t slot = 0; slot < M_MAX_SLOT; slot++) {
        const OBJECT *const obj = Object_GetBySlot(slot);
        if (obj != nullptr && obj->loaded) {
            M_PrintObject(fp, slot, obj);
        }
    }

    for (int32_t i = 0; i < Object_GetStaticObjects3DCount(); i++) {
        if (!Object_IsValidStatid3D(i)) {
            continue;
        }
        const STATIC_OBJECT_3D *const obj = Object_Get3DStatic(i);
        if (!obj->loaded) {
            continue;
        }
        fprintf(
            fp, "static %d collidable=%d visible=%d shatter=%d,%d\n", i,
            obj->collidable, obj->visible, obj->shatter.by_impact,
            obj->shatter.by_shot);
        fprintf(
            fp, "  draw %d,%d,%d,%d,%d,%d\n", obj->draw_bounds.min.x,
            obj->draw_bounds.max.x, obj->draw_bounds.min.y,
            obj->draw_bounds.max.y, obj->draw_bounds.min.z,
            obj->draw_bounds.max.z);
        fprintf(
            fp, "  collision %d,%d,%d,%d,%d,%d\n", obj->collision_bounds.min.x,
            obj->collision_bounds.max.x, obj->collision_bounds.min.y,
            obj->collision_bounds.max.y, obj->collision_bounds.min.z,
            obj->collision_bounds.max.z);
        char owner[32];
        snprintf(owner, sizeof(owner), "s%d", i);
        M_PrintMesh(fp, owner, obj->mesh_idx);
    }

    for (int32_t i = 0; i < Object_GetStaticObjects2DCount(); i++) {
        const STATIC_OBJECT_2D *const obj = Object_Get2DStatic(i);
        if (obj != nullptr && obj->loaded) {
            M_PrintSprites(fp, "static", i, obj->texture_idx, obj->frame_count);
        }
    }

    for (const ANIMATED_TEXTURE_RANGE *range =
             Output_GetAnimatedTextureRange(0);
         range != nullptr; range = range->next_range) {
        fprintf(fp, "animtex %d\n", range->num_textures);
        for (int32_t j = 0; j < range->num_textures; j++) {
            M_PrintTexture(fp, range->textures[j], 4);
            fputc('\n', fp);
        }
    }

    const SAMPLE_SLOT max_slot = Sound_GetMaxSlot();
    for (SAMPLE_SLOT slot = 0; slot <= max_slot; slot++) {
        const SAMPLE_INFO *const s = Sound_GetSample(slot);
        if (s == nullptr) {
            continue;
        }
        fprintf(
            fp,
            "sample %d number=%d vol=%d range=%d rand=%d pitch=%d flags=%d\n",
            slot, s->number, s->volume, s->range, s->randomness, s->pitch,
            s->flags.all);
    }
    fclose(fp);
}
