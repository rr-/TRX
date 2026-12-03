// GENERATED FILE - do not edit by hand.
// The binary record layouts the injection appliers read, as written by
// TRXModExporter --c-layouts from TRXInjectionTool sdk/Format.

#include <trx/game/inject2/layout.h>

static const M_RECORD m_FormatColour;
static const M_RECORD m_PaletteEntry;
static const M_RECORD m_TexturePages;
static const M_RECORD m_FormatUV;
static const M_RECORD m_ObjectTexture;
static const M_RECORD m_SpriteTexture;
static const M_RECORD m_SpriteSequence;
static const M_RECORD m_FormatVertex;
static const M_RECORD m_Face4;
static const M_RECORD m_Face3;
static const M_RECORD m_Mesh;
static const M_RECORD m_MeshPointers;
static const M_RECORD m_AnimChange;
static const M_RECORD m_AnimRange;
static const M_RECORD m_AnimCommand;
static const M_RECORD m_AnimBone;
static const M_RECORD m_FrameRotation;
static const M_RECORD m_AnimFrame;
static const M_RECORD m_FormatFixed32;
static const M_RECORD m_Animation;
static const M_RECORD m_Model;
static const M_RECORD m_StaticObject;
static const M_RECORD m_SfxSampleInline;
static const M_RECORD m_SfxSampleRef;
static const M_RECORD m_SfxSample;
static const M_RECORD m_Sfx;
static const M_RECORD m_FdTrigParam;
static const M_RECORD m_FdMusicOneShot;
static const M_RECORD m_FdInsert;
static const M_RECORD m_FdRoomShift;
static const M_RECORD m_FdTrigItem;
static const M_RECORD m_FdRoomProperties;
static const M_RECORD m_FdTrigType;
static const M_RECORD m_FdSectorOverwrite;
static const M_RECORD m_FdGlideCamera;
static const M_RECORD m_FdZoneFix;
static const M_RECORD m_FdPortalOverwrite;
static const M_RECORD m_FdClimbInsert;
static const M_RECORD m_FdTrigDelete;
static const M_RECORD m_FdTriangulation;
static const M_RECORD m_FdMineCart;
static const M_RECORD m_FdMaterial;
static const M_RECORD m_FdSectorExtension;
static const M_RECORD m_FdNamedTrigParam;
static const M_RECORD m_FdFix;
static const M_RECORD m_FloorDataEdit;
static const M_RECORD m_ItemPosEdit;
static const M_RECORD m_FaceEdit;
static const M_RECORD m_VertexEdit;
static const M_RECORD m_FaceEffectEdit;
static const M_RECORD m_MeshEdit;
static const M_RECORD m_TextureOverwrite;
static const M_RECORD m_RoomEditMeta;
static const M_RECORD m_RoomReface;
static const M_RECORD m_VertexRemap;
static const M_RECORD m_RoomMoveFace;
static const M_RECORD m_RoomMoveVertex;
static const M_RECORD m_RoomRotateFace;
static const M_RECORD m_RoomAddFace;
static const M_RECORD m_RoomAddVertex;
static const M_RECORD m_RoomAddSprite;
static const M_RECORD m_RoomAddStatic3D;
static const M_RECORD m_RoomEditStatic3D;
static const M_RECORD m_RoomSetVertexFlags;
static const M_RECORD m_RoomSetDoubleSided;
static const M_RECORD m_RoomSetPS1SemiTransparent;
static const M_RECORD m_RoomEdit;
static const M_RECORD m_VisPortalEdit;
static const M_RECORD m_CameraEdit;
static const M_RECORD m_FrameEdit;
static const M_RECORD m_Object3DEdit;
static const M_RECORD m_AnimCmdEdit;
static const M_RECORD m_SpriteEdit;
static const M_RECORD m_ObjTypeEdit;
static const M_RECORD m_FrameReplacementAnim;
static const M_RECORD m_FrameReplacement;
static const M_RECORD m_ItemFlagEdit;
static const M_RECORD m_AnimEdit;
static const M_RECORD m_AnimTextureEdit;
static const M_RECORD m_ObjLinkEdit;
static const M_RECORD m_ItemNameEdit;
static const M_RECORD m_PropInt;
static const M_RECORD m_PropFloat;
static const M_RECORD m_PropDouble;
static const M_RECORD m_PropBool;
static const M_RECORD m_PropXYZ;
static const M_RECORD m_PropRGB;
static const M_RECORD m_PropertyValue;
static const M_RECORD m_Property;
static const M_RECORD m_ObjectPropertyEdit;
static const M_RECORD m_ItemPropertyEdit;
static const M_RECORD m_PropertyEdit;
static const M_RECORD m_AnimTextureAdd;
static const M_RECORD m_MeshRotateFace;
static const M_RECORD m_MeshAddFace;
static const M_RECORD m_MeshFaceEdit;
static const M_RECORD m_CinematicFrame;
static const M_RECORD m_FlybyCamera;
static const M_RECORD m_DemoData;
static const M_RECORD m_Symbol;
static const M_RECORD m_OverlapIndices;
static const M_RECORD m_ItemMetaTest;
static const M_RECORD m_RoomCountTest;
static const M_RECORD m_FormatRoomInfo;
static const M_RECORD m_RoomMetaTest;
static const M_RECORD m_TextureSampleTest;
static const M_RECORD m_GameVersionTest;

static const M_FIELD m_FormatColour_Fields[] = {
    { "red", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "green", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "blue", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FormatColour = {
    "FormatColour", m_FormatColour_Fields, 3, nullptr, 0, INJECT2_U8, true
};

static const M_FIELD m_PaletteEntry_Fields[] = {
    { "colour", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatColour, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PaletteEntry = {
    "PaletteEntry", m_PaletteEntry_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_TexturePages_Fields[] = {
    { "pixels", INJECT2_U8, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_TexturePages = {
    "TexturePages", m_TexturePages_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FormatUV_Fields[] = {
    { "u_coord", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "u_pixel", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "v_coord", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "v_pixel", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FormatUV = {
    "FormatUV", m_FormatUV_Fields, 4, nullptr, 0, INJECT2_U8, true
};

static const M_FIELD m_ObjectTexture_Fields[] = {
    { "attribute", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "tile_and_flag", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "new_flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertices", INJECT2_RECORD, INJECT2_ARRAY_FIXED, INJECT2_U8, 4,
      &m_FormatUV, INJECT2_SIDECAR_NONE },
    { "original_u", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "original_v", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "width_minus_one", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "height_minus_one", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ObjectTexture = {
    "ObjectTexture", m_ObjectTexture_Fields, 8, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_SpriteTexture_Fields[] = {
    { "atlas", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "width", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "height", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "left", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "top", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "right", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "bottom", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_SpriteTexture = {
    "SpriteTexture", m_SpriteTexture_Fields, 9, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_SpriteSequence_Fields[] = {
    { "sprite", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "length", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "start_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_SpriteSequence = {
    "SpriteSequence", m_SpriteSequence_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FormatVertex_Fields[] = {
    { "x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FormatVertex = {
    "FormatVertex", m_FormatVertex_Fields, 3, nullptr, 0, INJECT2_U8, true
};

static const M_FIELD m_Face4_Fields[] = {
    { "vertices", INJECT2_U16, INJECT2_ARRAY_FIXED, INJECT2_U8, 4, nullptr,
      INJECT2_SIDECAR_NONE },
    { "texture", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "effects", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Face4 = { "Face4", m_Face4_Fields, 3,    nullptr,
                                  0,       INJECT2_U8,     false };

static const M_FIELD m_Face3_Fields[] = {
    { "vertices", INJECT2_U16, INJECT2_ARRAY_FIXED, INJECT2_U8, 3, nullptr,
      INJECT2_SIDECAR_NONE },
    { "texture", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "effects", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Face3 = { "Face3", m_Face3_Fields, 3,    nullptr,
                                  0,       INJECT2_U8,     false };

static const M_FIELD m_Mesh_Fields[] = {
    { "centre", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
    { "coll_radius", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertices", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_S16, 0,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
    { "normal_count", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "normals", INJECT2_RECORD, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
    { "lights", INJECT2_S16, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "textured_quads", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U16, 0,
      &m_Face4, INJECT2_SIDECAR_NONE },
    { "textured_triangles", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U16,
      0, &m_Face3, INJECT2_SIDECAR_NONE },
    { "coloured_quads", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U16, 0,
      &m_Face4, INJECT2_SIDECAR_NONE },
    { "coloured_triangles", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U16,
      0, &m_Face3, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Mesh = { "Mesh", m_Mesh_Fields, 10,   nullptr,
                                 0,      INJECT2_U8,    false };

static const M_FIELD m_MeshPointers_Fields[] = {
    { "pointers", INJECT2_U32, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_MeshPointers = {
    "MeshPointers", m_MeshPointers_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimChange_Fields[] = {
    { "state_id", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_anim_dispatches", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "anim_dispatch", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimChange = {
    "AnimChange", m_AnimChange_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimRange_Fields[] = {
    { "low", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "high", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "next_anim", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "next_frame", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimRange = {
    "AnimRange", m_AnimRange_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimCommand_Fields[] = {
    { "value", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimCommand = {
    "AnimCommand", m_AnimCommand_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimBone_Fields[] = {
    { "flags", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "offset_x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "offset_y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "offset_z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimBone = {
    "AnimBone", m_AnimBone_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FrameRotation_Fields[] = {
    { "x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FrameRotation = {
    "FrameRotation", m_FrameRotation_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimFrame_Fields[] = {
    { "min_x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "max_x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "min_y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "max_y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "min_z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "max_z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "offset_x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "offset_y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "offset_z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "rotations", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U16, 0,
      &m_FrameRotation, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimFrame = {
    "AnimFrame", m_AnimFrame_Fields, 10, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FormatFixed32_Fields[] = {
    { "whole", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "fraction", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FormatFixed32 = {
    "FormatFixed32", m_FormatFixed32_Fields, 2, nullptr, 0, INJECT2_U8, true
};

static const M_FIELD m_Animation_Fields[] = {
    { "frame_offset", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "frame_rate", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "frame_size", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "state_id", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "speed", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatFixed32, INJECT2_SIDECAR_NONE },
    { "accel", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatFixed32, INJECT2_SIDECAR_NONE },
    { "lateral_speed", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatFixed32, INJECT2_SIDECAR_NONE },
    { "lateral_accel", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatFixed32, INJECT2_SIDECAR_NONE },
    { "frame_start", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "frame_end", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "next_anim", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "next_frame", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_state_changes", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "state_change_offset", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "num_anim_commands", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "anim_command", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Animation = {
    "Animation", m_Animation_Fields, 16, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_Model_Fields[] = {
    { "id", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_meshes", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "mesh", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "mesh_tree", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "frame_offset", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "anim", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Model = { "Model", m_Model_Fields, 6,    nullptr,
                                  0,       INJECT2_U8,     false };

static const M_FIELD m_StaticObject_Fields[] = {
    { "id", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "mesh", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vis_box", INJECT2_S16, INJECT2_ARRAY_FIXED, INJECT2_U8, 6, nullptr,
      INJECT2_SIDECAR_NONE },
    { "coll_box", INJECT2_S16, INJECT2_ARRAY_FIXED, INJECT2_U8, 6, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_StaticObject = {
    "StaticObject", m_StaticObject_Fields, 5, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_SfxSampleInline_Fields[] = {
    { "wav_data", INJECT2_U8, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0, nullptr,
      INJECT2_SIDECAR_RAW },
};
static const M_RECORD m_SfxSampleInline = { "SfxSampleInline",
                                            m_SfxSampleInline_Fields,
                                            1,
                                            nullptr,
                                            0,
                                            INJECT2_U8,
                                            false };

static const M_FIELD m_SfxSampleRef_Fields[] = {
    { "index", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_SfxSampleRef = {
    "SfxSampleRef", m_SfxSampleRef_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_CASE m_SfxSample_Cases[] = {
    { "inline", 0, &m_SfxSampleInline },
    { "ref", 1, &m_SfxSampleRef },
};
static const M_RECORD m_SfxSample = {
    "SfxSample", nullptr, 0, m_SfxSample_Cases, 2, INJECT2_U8, false
};

static const M_FIELD m_Sfx_Fields[] = {
    { "id", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "volume", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "chance", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "pitch", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "range", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "characteristics", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "samples", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U8, 0,
      &m_SfxSample, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Sfx = { "Sfx", m_Sfx_Fields, 7,    nullptr,
                                0,     INJECT2_U8,   false };

static const M_FIELD m_FdTrigParam_Fields[] = {
    { "action_type", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "old_param", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "new_param", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdTrigParam = {
    "FdTrigParam", m_FdTrigParam_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_RECORD m_FdMusicOneShot = {
    "FdMusicOneShot", nullptr, 0, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdInsert_Fields[] = {
    { "data", INJECT2_U16, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdInsert = {
    "FdInsert", m_FdInsert_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdRoomShift_Fields[] = {
    { "x_shift", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z_shift", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y_shift", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdRoomShift = {
    "FdRoomShift", m_FdRoomShift_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdTrigItem_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "angle", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "intensity", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "name", INJECT2_STRING, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdTrigItem = {
    "FdTrigItem", m_FdTrigItem_Fields, 9, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdRoomProperties_Fields[] = {
    { "flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "reverb", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flip_group", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdRoomProperties = { "FdRoomProperties",
                                             m_FdRoomProperties_Fields,
                                             3,
                                             nullptr,
                                             0,
                                             INJECT2_U8,
                                             false };

static const M_FIELD m_FdTrigType_Fields[] = {
    { "new_type", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdTrigType = {
    "FdTrigType", m_FdTrigType_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdSectorOverwrite_Fields[] = {
    { "fd_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "box_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room_below", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "floor", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room_above", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "ceiling", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdSectorOverwrite = { "FdSectorOverwrite",
                                              m_FdSectorOverwrite_Fields,
                                              6,
                                              nullptr,
                                              0,
                                              INJECT2_U8,
                                              false };

static const M_FIELD m_FdGlideCamera_Fields[] = {
    { "timer", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "glide", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "shift", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdGlideCamera = {
    "FdGlideCamera", m_FdGlideCamera_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdZoneFix_Fields[] = {
    { "flip_off_ground", INJECT2_U16, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "flip_off_fly", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flip_on_ground", INJECT2_U16, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "flip_on_fly", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdZoneFix = {
    "FdZoneFix", m_FdZoneFix_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdPortalOverwrite_Fields[] = {
    { "wall", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "sky", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "pit", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdPortalOverwrite = { "FdPortalOverwrite",
                                              m_FdPortalOverwrite_Fields,
                                              3,
                                              nullptr,
                                              0,
                                              INJECT2_U8,
                                              false };

static const M_FIELD m_FdClimbInsert_Fields[] = {
    { "direction", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdClimbInsert = {
    "FdClimbInsert", m_FdClimbInsert_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_RECORD m_FdTrigDelete = { "FdTrigDelete", nullptr, 0, nullptr, 0,
                                         INJECT2_U8,     false };

static const M_FIELD m_FdTriangulation_Fields[] = {
    { "type", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "data", INJECT2_U16, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdTriangulation = { "FdTriangulation",
                                            m_FdTriangulation_Fields,
                                            2,
                                            nullptr,
                                            0,
                                            INJECT2_U8,
                                            false };

static const M_FIELD m_FdMineCart_Fields[] = {
    { "type", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdMineCart = {
    "FdMineCart", m_FdMineCart_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdMaterial_Fields[] = {
    { "material", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdMaterial = {
    "FdMaterial", m_FdMaterial_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FdSectorExtension_Fields[] = {
    { "additional_x_sectors", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "additional_z_sectors", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdSectorExtension = { "FdSectorExtension",
                                              m_FdSectorExtension_Fields,
                                              2,
                                              nullptr,
                                              0,
                                              INJECT2_U8,
                                              false };

static const M_FIELD m_FdNamedTrigParam_Fields[] = {
    { "action_type", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "old_param", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "symbol", INJECT2_SYMREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FdNamedTrigParam = { "FdNamedTrigParam",
                                             m_FdNamedTrigParam_Fields,
                                             3,
                                             nullptr,
                                             0,
                                             INJECT2_U8,
                                             false };

static const M_CASE m_FdFix_Cases[] = {
    { "trig_param", 0, &m_FdTrigParam },
    { "music_one_shot", 1, &m_FdMusicOneShot },
    { "insert", 2, &m_FdInsert },
    { "room_shift", 3, &m_FdRoomShift },
    { "trig_item", 4, &m_FdTrigItem },
    { "room_properties", 5, &m_FdRoomProperties },
    { "trig_type", 6, &m_FdTrigType },
    { "sector_overwrite", 7, &m_FdSectorOverwrite },
    { "glide_camera", 8, &m_FdGlideCamera },
    { "zone_fix", 9, &m_FdZoneFix },
    { "portal_overwrite", 10, &m_FdPortalOverwrite },
    { "climb_insert", 11, &m_FdClimbInsert },
    { "trig_delete", 12, &m_FdTrigDelete },
    { "triangulation", 13, &m_FdTriangulation },
    { "mine_cart", 14, &m_FdMineCart },
    { "material", 15, &m_FdMaterial },
    { "sector_extension", 16, &m_FdSectorExtension },
    { "named_trig_param", 17, &m_FdNamedTrigParam },
};
static const M_RECORD m_FdFix = { "FdFix", nullptr,     0,    m_FdFix_Cases,
                                  18,      INJECT2_U32, false };

static const M_FIELD m_FloorDataEdit_Fields[] = {
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "fixes", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0, &m_FdFix,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FloorDataEdit = {
    "FloorDataEdit", m_FloorDataEdit_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_ItemPosEdit_Fields[] = {
    { "item", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "angle", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ItemPosEdit = {
    "ItemPosEdit", m_ItemPosEdit_Fields, 6, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FaceEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "mesh", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "source_face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "target_faces", INJECT2_S16, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FaceEdit = {
    "FaceEdit", m_FaceEdit_Fields, 5, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_VertexEdit_Fields[] = {
    { "index", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "change", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_VertexEdit = {
    "VertexEdit", m_VertexEdit_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FaceEffectEdit_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "effects", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "reflective", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FaceEffectEdit = {
    "FaceEffectEdit", m_FaceEffectEdit_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_MeshEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "mesh", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "centre", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
    { "coll_radius", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face_edits", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0,
      &m_FaceEdit, INJECT2_SIDECAR_NONE },
    { "vertex_edits", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0,
      &m_VertexEdit, INJECT2_SIDECAR_NONE },
    { "face_effects", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0,
      &m_FaceEffectEdit, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_MeshEdit = {
    "MeshEdit", m_MeshEdit_Fields, 7, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_TextureOverwrite_Fields[] = {
    { "page", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "width", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "height", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "pixels", INJECT2_U32, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_PNG_RGBA },
};
static const M_RECORD m_TextureOverwrite = { "TextureOverwrite",
                                             m_TextureOverwrite_Fields,
                                             6,
                                             nullptr,
                                             0,
                                             INJECT2_U8,
                                             false };

static const M_FIELD m_RoomEditMeta_Fields[] = {
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_vertices", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_quads", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_triangles", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_sprites", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_static3ds", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "num_sectors", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomEditMeta = {
    "RoomEditMeta", m_RoomEditMeta_Fields, 7, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomReface_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "target_face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "source_room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "source_face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
    { "source_face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomReface = {
    "RoomReface", m_RoomReface_Fields, 5, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_VertexRemap_Fields[] = {
    { "index", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "new_vertex_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_VertexRemap = {
    "VertexRemap", m_VertexRemap_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomMoveFace_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "remaps", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_U32, 0,
      &m_VertexRemap, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomMoveFace = {
    "RoomMoveFace", m_RoomMoveFace_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomMoveVertex_Fields[] = {
    { "", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertex_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "dx", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "dy", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "dz", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "shade_change", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomMoveVertex = {
    "RoomMoveVertex", m_RoomMoveVertex_Fields, 6, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomRotateFace_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "rotations", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomRotateFace = {
    "RoomRotateFace", m_RoomRotateFace_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomAddFace_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "source_room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "source_face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertices", INJECT2_U16, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomAddFace = {
    "RoomAddFace", m_RoomAddFace_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomAddVertex_Fields[] = {
    { "", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "lighting", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomAddVertex = {
    "RoomAddVertex", m_RoomAddVertex_Fields, 5, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomAddSprite_Fields[] = {
    { "", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "object", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertex", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "frame", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomAddSprite = {
    "RoomAddSprite", m_RoomAddSprite_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomAddStatic3D_Fields[] = {
    { "", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "angle", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "intensity", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "object", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomAddStatic3D = { "RoomAddStatic3D",
                                            m_RoomAddStatic3D_Fields,
                                            7,
                                            nullptr,
                                            0,
                                            INJECT2_U8,
                                            false };

static const M_FIELD m_RoomEditStatic3D_Fields[] = {
    { "", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "static_mesh", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "angle", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "intensity", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomEditStatic3D = { "RoomEditStatic3D",
                                             m_RoomEditStatic3D_Fields,
                                             7,
                                             nullptr,
                                             0,
                                             INJECT2_U8,
                                             false };

static const M_FIELD m_RoomSetVertexFlags_Fields[] = {
    { "", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertex_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomSetVertexFlags = { "RoomSetVertexFlags",
                                               m_RoomSetVertexFlags_Fields,
                                               3,
                                               nullptr,
                                               0,
                                               INJECT2_U8,
                                               false };

static const M_FIELD m_RoomSetDoubleSided_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "double_sided", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomSetDoubleSided = { "RoomSetDoubleSided",
                                               m_RoomSetDoubleSided_Fields,
                                               3,
                                               nullptr,
                                               0,
                                               INJECT2_U8,
                                               false };

static const M_FIELD m_RoomSetPS1SemiTransparent_Fields[] = {
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "semi_transparent", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomSetPS1SemiTransparent = {
    "RoomSetPS1SemiTransparent",
    m_RoomSetPS1SemiTransparent_Fields,
    3,
    nullptr,
    0,
    INJECT2_U8,
    false
};

static const M_FIELD m_RoomEdit_Fields[] = {
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_CASE m_RoomEdit_Cases[] = {
    { "reface", 0, &m_RoomReface },
    { "move_face", 1, &m_RoomMoveFace },
    { "move_vertex", 2, &m_RoomMoveVertex },
    { "rotate_face", 3, &m_RoomRotateFace },
    { "add_face", 4, &m_RoomAddFace },
    { "add_vertex", 5, &m_RoomAddVertex },
    { "add_sprite", 6, &m_RoomAddSprite },
    { "add_static3d", 7, &m_RoomAddStatic3D },
    { "static3d", 8, &m_RoomEditStatic3D },
    { "set_vertex_flags", 9, &m_RoomSetVertexFlags },
    { "set_double_sided", 10, &m_RoomSetDoubleSided },
    { "set_ps1_semi_transparent", 11, &m_RoomSetPS1SemiTransparent },
};
static const M_RECORD m_RoomEdit = {
    "RoomEdit", m_RoomEdit_Fields, 1, m_RoomEdit_Cases, 12, INJECT2_U32, false
};

static const M_FIELD m_VisPortalEdit_Fields[] = {
    { "base_room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "link_room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "portal_index", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertex_changes", INJECT2_RECORD, INJECT2_ARRAY_FIXED, INJECT2_U8, 4,
      &m_FormatVertex, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_VisPortalEdit = {
    "VisPortalEdit", m_VisPortalEdit_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_CameraEdit_Fields[] = {
    { "index", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flag", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_CameraEdit = {
    "CameraEdit", m_CameraEdit_Fields, 6, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FrameEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "anim", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "packed_yz", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "packed_xy", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FrameEdit = {
    "FrameEdit", m_FrameEdit_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_Object3DEdit_Fields[] = {
    { "object", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "collidable", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "visible", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "coll_box", INJECT2_S16, INJECT2_ARRAY_FIXED, INJECT2_U8, 6, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vis_box", INJECT2_S16, INJECT2_ARRAY_FIXED, INJECT2_U8, 6, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Object3DEdit = {
    "Object3DEdit", m_Object3DEdit_Fields, 5, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimCmdEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "anim", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "raw_count", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "total_count", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimCmdEdit = {
    "AnimCmdEdit", m_AnimCmdEdit_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_SpriteEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "left", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "top", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "right", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "bottom", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_SpriteEdit = {
    "SpriteEdit", m_SpriteEdit_Fields, 5, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_ObjTypeEdit_Fields[] = {
    { "base_object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "target_object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ObjTypeEdit = {
    "ObjTypeEdit", m_ObjTypeEdit_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FrameReplacementAnim_Fields[] = {
    { "anim", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "frames", INJECT2_U16, INJECT2_ARRAY_PREFIX, INJECT2_S32, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FrameReplacementAnim = { "FrameReplacementAnim",
                                                 m_FrameReplacementAnim_Fields,
                                                 2,
                                                 nullptr,
                                                 0,
                                                 INJECT2_U8,
                                                 false };

static const M_FIELD m_FrameReplacement_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "anims", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_S32, 0,
      &m_FrameReplacementAnim, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FrameReplacement = { "FrameReplacement",
                                             m_FrameReplacement_Fields,
                                             2,
                                             nullptr,
                                             0,
                                             INJECT2_U8,
                                             false };

static const M_FIELD m_ItemFlagEdit_Fields[] = {
    { "item", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ItemFlagEdit = {
    "ItemFlagEdit", m_ItemFlagEdit_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "anim", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "speed", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatFixed32, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimEdit = {
    "AnimEdit", m_AnimEdit_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_AnimTextureEdit_Fields[] = {
    { "index", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "textures", INJECT2_U16, INJECT2_ARRAY_PREFIX, INJECT2_S32, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimTextureEdit = { "AnimTextureEdit",
                                            m_AnimTextureEdit_Fields,
                                            2,
                                            nullptr,
                                            0,
                                            INJECT2_U8,
                                            false };

static const M_FIELD m_ObjLinkEdit_Fields[] = {
    { "base_object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "source_object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      nullptr, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ObjLinkEdit = {
    "ObjLinkEdit", m_ObjLinkEdit_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_ItemNameEdit_Fields[] = {
    { "item", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "name", INJECT2_STRING, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ItemNameEdit = {
    "ItemNameEdit", m_ItemNameEdit_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_PropInt_Fields[] = {
    { "value", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PropInt = { "PropInt", m_PropInt_Fields, 1,    nullptr,
                                    0,         INJECT2_U8,       false };

static const M_FIELD m_PropFloat_Fields[] = {
    { "value", INJECT2_F32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PropFloat = {
    "PropFloat", m_PropFloat_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_PropDouble_Fields[] = {
    { "value", INJECT2_F64, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PropDouble = {
    "PropDouble", m_PropDouble_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_PropBool_Fields[] = {
    { "value", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PropBool = {
    "PropBool", m_PropBool_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_PropXYZ_Fields[] = {
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PropXYZ = { "PropXYZ", m_PropXYZ_Fields, 3,    nullptr,
                                    0,         INJECT2_U8,       false };

static const M_FIELD m_PropRGB_Fields[] = {
    { "value", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatColour, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_PropRGB = { "PropRGB", m_PropRGB_Fields, 1,    nullptr,
                                    0,         INJECT2_U8,       false };

static const M_CASE m_PropertyValue_Cases[] = {
    { "int", 0, &m_PropInt },       { "float", 1, &m_PropFloat },
    { "double", 2, &m_PropDouble }, { "bool", 3, &m_PropBool },
    { "xyz", 4, &m_PropXYZ },       { "rgb", 5, &m_PropRGB },
};
static const M_RECORD m_PropertyValue = {
    "PropertyValue", nullptr, 0, m_PropertyValue_Cases, 6, INJECT2_S32, false
};

static const M_FIELD m_Property_Fields[] = {
    { "name", INJECT2_STRING, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "value", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_PropertyValue, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Property = {
    "Property", m_Property_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_ObjectPropertyEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "properties", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_S32, 0,
      &m_Property, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ObjectPropertyEdit = { "ObjectPropertyEdit",
                                               m_ObjectPropertyEdit_Fields,
                                               2,
                                               nullptr,
                                               0,
                                               INJECT2_U8,
                                               false };

static const M_FIELD m_ItemPropertyEdit_Fields[] = {
    { "item", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "properties", INJECT2_RECORD, INJECT2_ARRAY_PREFIX, INJECT2_S32, 0,
      &m_Property, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ItemPropertyEdit = { "ItemPropertyEdit",
                                             m_ItemPropertyEdit_Fields,
                                             2,
                                             nullptr,
                                             0,
                                             INJECT2_U8,
                                             false };

static const M_CASE m_PropertyEdit_Cases[] = {
    { "object_property_edit", 0, &m_ObjectPropertyEdit },
    { "item_property_edit", 1, &m_ItemPropertyEdit },
};
static const M_RECORD m_PropertyEdit = {
    "PropertyEdit", nullptr, 0, m_PropertyEdit_Cases, 2, INJECT2_S32, false
};

static const M_FIELD m_AnimTextureAdd_Fields[] = {
    { "textures", INJECT2_U16, INJECT2_ARRAY_PREFIX, INJECT2_S32, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_AnimTextureAdd = {
    "AnimTextureAdd", m_AnimTextureAdd_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_MeshRotateFace_Fields[] = {
    { "face", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "rotations", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_MeshRotateFace = {
    "MeshRotateFace", m_MeshRotateFace_Fields, 2, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_MeshAddFace_Fields[] = {
    { "texture", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "effects", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertices", INJECT2_U16, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_MeshAddFace = {
    "MeshAddFace", m_MeshAddFace_Fields, 3, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_MeshFaceEdit_Fields[] = {
    { "object", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "mesh", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "face_type", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_CASE m_MeshFaceEdit_Cases[] = {
    { "rotate_face", 0, &m_MeshRotateFace },
    { "add_face", 1, &m_MeshAddFace },
};
static const M_RECORD m_MeshFaceEdit = { "MeshFaceEdit",
                                         m_MeshFaceEdit_Fields,
                                         3,
                                         m_MeshFaceEdit_Cases,
                                         2,
                                         INJECT2_U32,
                                         false };

static const M_FIELD m_CinematicFrame_Fields[] = {
    { "target_x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "target_y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "target_z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "pos_z", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "pos_y", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "pos_x", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "fov", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "roll", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_CinematicFrame = {
    "CinematicFrame", m_CinematicFrame_Fields, 8, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FlybyCamera_Fields[] = {
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "dx", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "dy", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "dz", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "sequence", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "index", INJECT2_U8, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "fov", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "roll", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "timer", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "speed", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flags", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room", INJECT2_U32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FlybyCamera = {
    "FlybyCamera", m_FlybyCamera_Fields, 14, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_DemoData_Fields[] = {
    { "words", INJECT2_U32, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_DemoData = {
    "DemoData", m_DemoData_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_Symbol_Fields[] = {
    { "context", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "slot", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "name", INJECT2_STRING, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "flags", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_Symbol = { "Symbol", m_Symbol_Fields, 4,    nullptr,
                                   0,        INJECT2_U8,      false };

static const M_FIELD m_OverlapIndices_Fields[] = {
    { "indices", INJECT2_U32, INJECT2_ARRAY_IMPLIED, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_OverlapIndices = {
    "OverlapIndices", m_OverlapIndices_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_ItemMetaTest_Fields[] = {
    { "index", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "type", INJECT2_OBJREF, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "room", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "angle", INJECT2_S16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_ItemMetaTest = {
    "ItemMetaTest", m_ItemMetaTest_Fields, 7, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_RoomCountTest_Fields[] = {
    { "count", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomCountTest = {
    "RoomCountTest", m_RoomCountTest_Fields, 1, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_FormatRoomInfo_Fields[] = {
    { "x", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y_bottom", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "y_top", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_FormatRoomInfo = {
    "FormatRoomInfo", m_FormatRoomInfo_Fields, 4, nullptr, 0, INJECT2_U8, true
};

static const M_FIELD m_RoomMetaTest_Fields[] = {
    { "index", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "info", INJECT2_RECORD, INJECT2_ARRAY_NONE, INJECT2_U8, 0,
      &m_FormatRoomInfo, INJECT2_SIDECAR_NONE },
    { "x_size", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "z_size", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_RoomMetaTest = {
    "RoomMetaTest", m_RoomMetaTest_Fields, 4, nullptr, 0, INJECT2_U8, false
};

static const M_FIELD m_TextureSampleTest_Fields[] = {
    { "texture_index", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "blending_mode", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "atlas", INJECT2_U16, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
    { "vertices", INJECT2_RECORD, INJECT2_ARRAY_FIXED, INJECT2_U8, 4,
      &m_FormatUV, INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_TextureSampleTest = { "TextureSampleTest",
                                              m_TextureSampleTest_Fields,
                                              4,
                                              nullptr,
                                              0,
                                              INJECT2_U8,
                                              false };

static const M_FIELD m_GameVersionTest_Fields[] = {
    { "game", INJECT2_S32, INJECT2_ARRAY_NONE, INJECT2_U8, 0, nullptr,
      INJECT2_SIDECAR_NONE },
};
static const M_RECORD m_GameVersionTest = { "GameVersionTest",
                                            m_GameVersionTest_Fields,
                                            1,
                                            nullptr,
                                            0,
                                            INJECT2_U8,
                                            false };

const INJECT2_BLOCK g_Inject2Blocks[] = {
    { 0, 0, "palette", &m_PaletteEntry, INJECT2_SPECIAL_NONE },
    { 0, 1, "texture_pages", &m_TexturePages, INJECT2_SPECIAL_TEXTURE_PAGES },
    { 1, 2, "object_textures", &m_ObjectTexture, INJECT2_SPECIAL_NONE },
    { 1, 3, "sprite_textures", &m_SpriteTexture, INJECT2_SPECIAL_NONE },
    { 1, 4, "sprite_sequences", &m_SpriteSequence, INJECT2_SPECIAL_NONE },
    { 2, 5, "object_meshes", &m_Mesh, INJECT2_SPECIAL_NONE },
    { 2, 6, "mesh_pointers", &m_MeshPointers, INJECT2_SPECIAL_U32_LIST },
    { 3, 7, "anim_changes", &m_AnimChange, INJECT2_SPECIAL_NONE },
    { 3, 8, "anim_ranges", &m_AnimRange, INJECT2_SPECIAL_NONE },
    { 3, 9, "anim_commands", &m_AnimCommand, INJECT2_SPECIAL_NONE },
    { 3, 10, "anim_bones", &m_AnimBone, INJECT2_SPECIAL_NONE },
    { 3, 11, "anim_frames", &m_AnimFrame, INJECT2_SPECIAL_NONE },
    { 3, 12, "anims", &m_Animation, INJECT2_SPECIAL_NONE },
    { 4, 13, "objects", &m_Model, INJECT2_SPECIAL_NONE },
    { 4, 29, "static_objects", &m_StaticObject, INJECT2_SPECIAL_NONE },
    { 5, 14, "sample_infos", &m_Sfx, INJECT2_SPECIAL_NONE },
    { 5, 41, "named_sample_infos", &m_Sfx, INJECT2_SPECIAL_NONE },
    { 6, 17, "floor_edits", &m_FloorDataEdit, INJECT2_SPECIAL_NONE },
    { 6, 18, "item_pos_edits", &m_ItemPosEdit, INJECT2_SPECIAL_NONE },
    { 6, 19, "mesh_edits", &m_MeshEdit, INJECT2_SPECIAL_NONE },
    { 6, 20, "texture_edits", &m_TextureOverwrite, INJECT2_SPECIAL_NONE },
    { 6, 21, "room_edit_meta", &m_RoomEditMeta, INJECT2_SPECIAL_NONE },
    { 6, 22, "room_edits", &m_RoomEdit, INJECT2_SPECIAL_NONE },
    { 6, 23, "vis_portal_edits", &m_VisPortalEdit, INJECT2_SPECIAL_NONE },
    { 6, 24, "camera_edits", &m_CameraEdit, INJECT2_SPECIAL_NONE },
    { 6, 25, "frame_edits", &m_FrameEdit, INJECT2_SPECIAL_NONE },
    { 6, 26, "object_3d_edits", &m_Object3DEdit, INJECT2_SPECIAL_NONE },
    { 6, 27, "anim_cmd_edits", &m_AnimCmdEdit, INJECT2_SPECIAL_NONE },
    { 6, 28, "sprite_edits", &m_SpriteEdit, INJECT2_SPECIAL_NONE },
    { 6, 31, "obj_type_edits", &m_ObjTypeEdit, INJECT2_SPECIAL_NONE },
    { 6, 32, "frame_replace", &m_FrameReplacement, INJECT2_SPECIAL_NONE },
    { 6, 33, "item_flag_edits", &m_ItemFlagEdit, INJECT2_SPECIAL_NONE },
    { 6, 34, "anim_edits", &m_AnimEdit, INJECT2_SPECIAL_NONE },
    { 6, 35, "anim_textures", &m_AnimTextureEdit, INJECT2_SPECIAL_NONE },
    { 6, 36, "obj_link_edits", &m_ObjLinkEdit, INJECT2_SPECIAL_NONE },
    { 6, 37, "item_name_edits", &m_ItemNameEdit, INJECT2_SPECIAL_NONE },
    { 6, 39, "property_edits", &m_PropertyEdit, INJECT2_SPECIAL_NONE },
    { 6, 42, "anim_texture_adds", &m_AnimTextureAdd, INJECT2_SPECIAL_NONE },
    { 6, 45, "mesh_face_edits", &m_MeshFaceEdit, INJECT2_SPECIAL_NONE },
    { 7, 30, "cinematic_frames", &m_CinematicFrame, INJECT2_SPECIAL_NONE },
    { 7, 38, "flyby_cameras", &m_FlybyCamera, INJECT2_SPECIAL_NONE },
    { 7, 43, "demo_data", &m_DemoData, INJECT2_SPECIAL_U32_LIST },
    { 8, 40, "symbols", &m_Symbol, INJECT2_SPECIAL_NONE },
    { 9, 44, "overlap_indices", &m_OverlapIndices, INJECT2_SPECIAL_U32_LIST },
    { -1, -1, nullptr, nullptr, INJECT2_SPECIAL_NONE },
};

const INJECT2_TEST g_Inject2Tests[] = {
    { 0, 1, "item_meta", &m_ItemMetaTest },
    { 1, 1, "room_count", &m_RoomCountTest },
    { 2, 1, "room_meta", &m_RoomMetaTest },
    { 3, 1, "texture_sample", &m_TextureSampleTest },
    { 4, 1, "game_version", &m_GameVersionTest },
    { -1, 0, nullptr, nullptr },
};

const INJECT2_CHUNK g_Inject2Chunks[] = {
    { 8, 1 }, { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 1 },  { 4, 1 },
    { 5, 1 }, { 7, 1 }, { 6, 1 }, { 9, 1 }, { -1, 0 },
};

const char *g_Inject2FileTypes[] = {
    "general",       "braid",       "texture_fix",
    "ps1_sfx",       "floor_data",  "lara_anims",
    "item_position", "ps1_enemy",   "alter_anim_sprite",
    "skybox",        "ps1_crystal", "ps1_blend",
    nullptr,
};
