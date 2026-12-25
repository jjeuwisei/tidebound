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

static GLuint Load_Texture(const char *filename)
{
  SDL_Surface *image = IMG_Load(filename);
  if(!image) 
  {
    fprintf(stderr, "Error reading image: %s\n", IMG_GetError());
    return 0;
  }

  SDL_Surface *rgba = SDL_ConvertSurfaceFormat(image, SDL_PIXELFORMAT_RGBA32, 0);

  SDL_FreeSurface(image);
  if(!rgba)
  {
    fprintf(stderr, "Error converting format: %s", SDL_GetError());
    return 0;
  }

  GLuint texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

  glTexImage2D( GL_TEXTURE_2D, 0, GL_RGBA8, rgba->w, rgba->h, 0, GL_RGBA, 
      GL_UNSIGNED_BYTE, rgba->pixels);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glBindTexture(GL_TEXTURE_2D, 0);

  SDL_FreeSurface(rgba);

  return texture;
}
#endif
