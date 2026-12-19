#ifndef LOAD_H
#define LOAD_H

#include <SDL.h>
#include <SDL_opengl.h>

static PFNGLCREATESHADERPROC CreateShader;
static PFNGLSHADERSOURCEPROC ShaderSource;
static PFNGLCOMPILESHADERPROC CompileShader;
static PFNGLGETSHADERIVPROC GetShaderiv;
static PFNGLGETSHADERINFOLOGPROC GetShaderInfoLog;
static PFNGLCREATEPROGRAMPROC CreateProgram;
static PFNGLATTACHSHADERPROC AttachShader;
static PFNGLBINDATTRIBLOCATIONPROC BindAttribLocation;
static PFNGLLINKPROGRAMPROC LinkProgram;
static PFNGLGETPROGRAMIVPROC GetProgramiv;
static PFNGLGETPROGRAMINFOLOGPROC GetProgramInfoLog;
static PFNGLUSEPROGRAMPROC UseProgram;
static PFNGLDELETESHADERPROC DeleteShader;
static PFNGLGENVERTEXARRAYSPROC GenVertexArrays;
static PFNGLBINDVERTEXARRAYPROC BindVertexArray;
static PFNGLGENBUFFERSPROC GenBuffers;
static PFNGLBINDBUFFERPROC BindBuffer;
static PFNGLBUFFERDATAPROC BufferData;
static PFNGLENABLEVERTEXATTRIBARRAYPROC EnableVertexAttribArray;
static PFNGLVERTEXATTRIBPOINTERPROC VertexAttribPointer;
static PFNGLGETUNIFORMLOCATIONPROC GetUniformLocation;
static PFNGLUNIFORM3FPROC Uniform3f;
static PFNGLUNIFORM1IPROC Uniform1i;

static void *entry(const char *name)
{
    void *address = SDL_GL_GetProcAddress(name);

    assert(address);
    return address;
}

static void load_gl(void)
{
    CreateShader =
        (PFNGLCREATESHADERPROC)entry("glCreateShader");
    ShaderSource =
        (PFNGLSHADERSOURCEPROC)entry("glShaderSource");
    CompileShader =
        (PFNGLCOMPILESHADERPROC)entry("glCompileShader");
    GetShaderiv =
        (PFNGLGETSHADERIVPROC)entry("glGetShaderiv");
    GetShaderInfoLog =
        (PFNGLGETSHADERINFOLOGPROC)entry("glGetShaderInfoLog");
    CreateProgram =
        (PFNGLCREATEPROGRAMPROC)entry("glCreateProgram");
    AttachShader =
      (PFNGLATTACHSHADERPROC)entry("glAttachShader");
    BindAttribLocation = 
      (PFNGLBINDATTRIBLOCATIONPROC)entry("glBindAttribLocation");
    LinkProgram = 
      (PFNGLLINKPROGRAMPROC)entry("glLinkProgram");
    GetProgramiv = 
      (PFNGLGETPROGRAMIVPROC)entry("glGetProgramiv");
    GetProgramInfoLog = 
      (PFNGLGETPROGRAMINFOLOGPROC)entry("glGetProgramInfoLog");
    UseProgram = 
      (PFNGLUSEPROGRAMPROC)entry("glUseProgram");
    DeleteShader = 
      (PFNGLDELETESHADERPROC)entry("glDeleteShader");
    GenVertexArrays = 
      (PFNGLGENVERTEXARRAYSPROC)entry("glGenVertexArrays");
    BindVertexArray = 
      (PFNGLBINDVERTEXARRAYPROC)entry("glBindVertexArray");
    GenBuffers = 
      (PFNGLGENBUFFERSPROC)entry("glGenBuffers");
    BindBuffer = 
      (PFNGLBINDBUFFERPROC)entry("glBindBuffer");
    BufferData =
      (PFNGLBUFFERDATAPROC)entry("glBufferData");
    EnableVertexAttribArray = 
      (PFNGLENABLEVERTEXATTRIBARRAYPROC)entry("glEnableVertexAttribArray");
    VertexAttribPointer = 
      (PFNGLVERTEXATTRIBPOINTERPROC)entry("glVertexAttribPointer");
    GetUniformLocation = 
      (PFNGLGETUNIFORMLOCATIONPROC)entry("glGetUniformLocation");
    Uniform3f = 
      (PFNGLUNIFORM3FPROC)entry("glUniform3f");
    Uniform1i = 
      (PFNGLUNIFORM1IPROC)entry("glUniform1i");
}

#endif

