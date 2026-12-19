#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_opengl.h>
#include <stdio.h>

#define assert(expression) if(!(expression)) {*(int *)0 = 0;}
#define min(A, B) A < B ? A : B;

#include "load.h"
#include "shader.h"

typedef struct
{
  float x, y;
} vec2;

static void move(vec2 *pos, float dt)
{
  float speed = 200.0;
  vec2 *p = pos;
  p->x += speed * dt;
  p->y += speed * dt;
}

int main()
{
  SDL_SetMainReady();
  SDL_SetMainReady();
  if(SDL_Init(SDL_INIT_VIDEO) != 0)
  {
    fprintf(stderr, "failed to init sdl: %s\n", SDL_GetError());
    return 1;
  }
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#ifdef __APPLE__
  SDL_GL_SetAttribute
    (SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#endif
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
  const char *title = "Tidebound";
  SDL_Window *window = 
    SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        960, 540, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  if(!window)
  {
    fprintf(stderr, "failed to create window: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_GLContext context = SDL_GL_CreateContext(window);
  if(!context)
  {
    fprintf(stderr, "failed to create context: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  int vsync = SDL_GL_SetSwapInterval(1) == 0;
  vec2 vertices[6] = 
  {  
    { 0,   0},
    {64, 64},
    { 64, 0},
    { 0,   0},
    {64, 64},
    {0, 64},
  };

  load_gl();
  GLuint vbo, vao;
  GenBuffers(1, &vbo);
  BindBuffer(GL_ARRAY_BUFFER, vbo);
  GenVertexArrays(1, &vao);
  BindVertexArray(vao);
  EnableVertexAttribArray(0);
  VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vec2), (void *)0);
  BufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  GLuint shader = BuildProgram("vertexShader.glsl", "fragmentShader.glsl");
  UseProgram(shader);

  int running = 1;
  while(running)
  {
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
      if(event.type == SDL_QUIT) running = 0;
    }
    int w, h;
    SDL_GL_GetDrawableSize(window, &w, &h);
    float scale = min(w / h, h / w);
    int width = (int)(width * scale);
    int height = (int)(height * scale);
    glViewport((w - width) / height, (h - height) / width, width, height);
    glClearColor(0.5, 0.5, 0.5, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glDrawArrays(GL_TRIANGLES, 0, 6);
    SDL_GL_SwapWindow(window);
    if(!vsync) SDL_Delay(16);
  }
  vec2 pos;
  pos.x = 50.0;
  pos.y = 50.0;
  for(int i = 0; i < 60; ++i)
    move(&pos, 1.0 / 60);

  printf("x: %.2f, y: %.2f\n", pos.x, pos.y);

  SDL_GL_DeleteContext(context);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0; 
}
