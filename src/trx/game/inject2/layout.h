#pragma once

// The binary records the injection appliers read, described as tables so that
// one encoder can write any of them from a mod's text. layout_gen.c holds the
// tables.

#include <stdint.h>

typedef enum {
    INJECT2_U8,
    INJECT2_S8,
    INJECT2_S16,
    INJECT2_U16,
    INJECT2_S32,
    INJECT2_U32,
    INJECT2_F32,
    INJECT2_F64,
    INJECT2_STRING,
    INJECT2_OBJREF,
    INJECT2_SYMREF,
    INJECT2_RECORD,
} INJECT2_TYPE;

typedef enum {
    INJECT2_ARRAY_NONE,
    INJECT2_ARRAY_PREFIX,
    INJECT2_ARRAY_FIXED,
    INJECT2_ARRAY_IMPLIED,
} INJECT2_ARRAY;

// A field whose values a mod keeps in a file of its own: the text names the
// file, and the encoder writes the file's content in place of the values.
typedef enum {
    INJECT2_SIDECAR_NONE,
    INJECT2_SIDECAR_RAW,
    INJECT2_SIDECAR_PNG_RGBA,
} INJECT2_SIDECAR;

// A block whose single record spans the whole block.
typedef enum {
    INJECT2_SPECIAL_NONE,
    INJECT2_SPECIAL_TEXTURE_PAGES,
    INJECT2_SPECIAL_U32_LIST,
} INJECT2_SPECIAL;

typedef struct M_RECORD M_RECORD;

// A field with an empty name is reserved: the encoder writes zero, and a mod
// cannot set it.
typedef struct {
    const char *name;
    INJECT2_TYPE type;
    INJECT2_ARRAY array;
    INJECT2_TYPE count_type;
    int32_t fixed_count;
    const M_RECORD *record;
    INJECT2_SIDECAR sidecar;
} M_FIELD;

typedef struct {
    const char *name;
    int32_t discriminator;
    const M_RECORD *record;
} M_CASE;

// A record is written as its fields in order. A union writes its
// discriminator, the base fields, then the fields of the case. A struct is a
// small fixed record that the text writes as an array, such as a vertex.
struct M_RECORD {
    const char *name;
    const M_FIELD *fields;
    int32_t field_count;
    const M_CASE *cases;
    int32_t case_count;
    INJECT2_TYPE discriminator_type;
    bool is_struct;
};

typedef struct {
    int32_t chunk_type;
    int32_t block_type;
    const char *name;
    const M_RECORD *record;
    INJECT2_SPECIAL special;
} INJECT2_BLOCK;

typedef struct {
    int32_t test_type;
    int32_t version;
    const char *name;
    const M_RECORD *record;
} INJECT2_TEST;

typedef struct {
    int32_t chunk_type;
    int32_t version;
} INJECT2_CHUNK;

// Terminated by an entry with a negative type.
extern const INJECT2_BLOCK g_Inject2Blocks[];
extern const INJECT2_TEST g_Inject2Tests[];
// In the order the chunks are written.
extern const INJECT2_CHUNK g_Inject2Chunks[];
// Indexed by INJECTION_FILE_TYPE, terminated by nullptr.
extern const char *g_Inject2FileTypes[];
