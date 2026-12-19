#ifndef SHADER_H
#define SHADER_H
#include <stdlib.h>

static void read_file(const char *filename, char *store, size_t capacity)
{
  FILE *file = fopen(filename, "rb");
  assert(file);
  fseek(file, 0, SEEK_END);
  long length = ftell(file);
  assert(length > 0 && length <= capacity);
  fseek(file, 0, SEEK_SET);

  size_t bytes = fread(store, 1, (size_t)length, file);
  assert(bytes && bytes <= capacity);
  store[bytes] = '\0';
}


static GLuint BuildShader(GLenum type, const char *source)
{
  GLuint id = CreateShader(type);
  ShaderSource(id, 1, &source, NULL);
  CompileShader(id);
  GLint ok;
  GetShaderiv(id, GL_COMPILE_STATUS, &ok);
  if(!ok)
  {
    char log[1024];
    GetShaderInfoLog(id, sizeof(log), NULL, log);
    fprintf(stderr, "Error compiling shader: %s", log);
  }
  return id;
}

static GLuint BuildProgram(const char *vertexPath, const char *fragmentPath)
{
  char vs[2048];
  read_file(vertexPath, vs, sizeof(vs));
  GLuint vertexShader = BuildShader(GL_VERTEX_SHADER, vs);
  char fs[2048];
  read_file(fragmentPath, fs, sizeof(fs));
  GLuint fragmentShader = BuildShader(GL_FRAGMENT_SHADER, fs);

  GLuint program = CreateProgram();
  AttachShader(program, vertexShader);
  AttachShader(program, fragmentShader);
  LinkProgram(program);
  GLint ok;
  GetProgramiv(program, GL_LINK_STATUS, &ok);
  if(!ok)
  {
    char log[1024];
    GetProgramInfoLog(program, sizeof(log), NULL, log);
    fprintf(stderr, "Error compiling shader: %s", log);
  }

  return program;
}
#endif
