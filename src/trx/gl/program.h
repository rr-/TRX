#pragma once

#include <trx/core/result.h>
#include <trx/gl/enum.h>

#include <GL/glew.h>

typedef struct {
    char *path;
    bool initialized;
    GLuint id;
} TRX_GL_PROGRAM;

// Returns the text that replaces an included shader file, or nullptr to keep
// the text of the file. The name is as the #include line spells it. The
// returned text is freed with Memory_Free.
typedef char *(*TRX_GL_INCLUDE_FILTER)(const char *name, const char *text);

// Sets the function that may replace the text of each included file, or
// nullptr for none.
void TRX_GL_Program_SetIncludeFilter(TRX_GL_INCLUDE_FILTER filter);

// Expands the #include lines of shader source. Each name is a path relative
// to dir, and an included file can include other files.
RESULT TRX_GL_Program_ExpandIncludes(
    const char *src, const char *dir, char **out_result);

RESULT TRX_GL_Program_Init(TRX_GL_PROGRAM *program);
void TRX_GL_Program_Close(TRX_GL_PROGRAM *program);

void TRX_GL_Program_Bind(const TRX_GL_PROGRAM *program);
// Compiles one stage of a shader file and attaches it to the program. The
// stage is selected with type, and the file sees a VERTEX, GEOMETRY, or
// FRAGMENT define for it. Pass extra preprocessor text as defines, or nullptr
// for none; every stage of one program must receive the same text, because the
// stages have to agree on the interfaces it selects.
RESULT TRX_GL_Program_AttachShader(
    TRX_GL_PROGRAM *program, GLenum type, const char *path,
    const char *defines);
RESULT TRX_GL_Program_Link(TRX_GL_PROGRAM *program);
void TRX_GL_Program_FragmentData(TRX_GL_PROGRAM *program, const char *name);
GLint TRX_GL_Program_UniformLocation(TRX_GL_PROGRAM *program, const char *name);

void TRX_GL_Program_Uniform4f(
    TRX_GL_PROGRAM *program, GLint loc, GLfloat v0, GLfloat v1, GLfloat v2,
    GLfloat v3);
void TRX_GL_Program_Uniform1i(TRX_GL_PROGRAM *program, GLint loc, GLint v0);
void TRX_GL_Program_Uniform1f(TRX_GL_PROGRAM *program, GLint loc, GLfloat v0);
void TRX_GL_Program_Uniform2f(
    TRX_GL_PROGRAM *program, GLint loc, GLfloat v0, GLfloat v1);
