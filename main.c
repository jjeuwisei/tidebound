#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_opengl.h>
#include <stdio.h>

#define arraycount(value) sizeof(value) / sizeof((value)[0])
#define assert(expression) if(!(expression)) {__builtin_trap();}
#define min(A, B) ((A) < (B) ? A : B)

#include "load.h"
#include "shader.h"
#include "math.h"

typedef struct
{
  float x, y;
} vec2;
static vec2 Vec2(float x, float y)
{
  return (vec2){x, y};
};
static vec2 Add(vec2 a, vec2 b)
{
  return Vec2(a.x + b.x, a.y + b.y);
}
static vec2 Sub(vec2 x, vec2 y)
{
  return Vec2(x.x - y.x, x.y - y.y);
}
static vec2 Mul(vec2 x, float s)
{
  return Vec2(x.x * s, x.y * s);
}

static float dot(vec2 x, vec2 y)
{
  return x.x * y.x + x.y * y.y;
}

static vec2 normalize(vec2 x)
{
  float length = sqrtf(dot(x, x));
  if(length == 0.0f) return Vec2(0, 0);
  return Vec2(x.x / length, x.y / length);
}

typedef struct
{
  vec2 pos;
  float speed;
  int waypointIndex;
  int alive;
  int health;
} enemy;

typedef struct
{
  enemy *enemyList;
  vec2 *waypointList;
  int lives;
} game;

static int enemyListIndex;
static float accumulator;
static float cooldown = .1f;
static void spawn_enemy(game *Game)
{
  enemy *Enemy = Game->enemyList;
  if(enemyListIndex == 20) return;
  if(accumulator >= .5f) 
  {
    Enemy[enemyListIndex] = (enemy){Vec2(0, 0), 200.0f, 1, 1, 5};
    accumulator -= .5f;
    enemyListIndex++;
  }
}

static void update_enemy(game *Game, size_t enemyListCount, const vec2 *target, size_t targetcount, float dt)
{
  if(Game->lives == 0) return;
  enemy *e = Game->enemyList;
  for(size_t i = 0; i < enemyListCount; ++i)
  {
    enemy *Enemy = &e[i];
    if(!Enemy->alive || !Enemy->health) continue;
    int j = Enemy->waypointIndex;
    if(j == targetcount)
    {
      Enemy->alive = 0;
      Enemy->health = 0;
      Game->lives -= 1;
      continue;
    }
    vec2 distance = Sub(target[j], Enemy->pos);
    float distanceSq = dot(distance, distance);
    float WaypointRadiusSq = 30 * 30;
    vec2 DistanceNorm = normalize(distance);
    float stepLength = Enemy->speed * dt;
    vec2 step;
    if(distanceSq < stepLength * stepLength )
    {
      step = distance;
      Enemy->waypointIndex++;
    }
    else
    {
      step = Mul(DistanceNorm, stepLength);
    }

    Enemy->pos = Add(Enemy->pos, step); 
  }
}


static void tower_hit(vec2 pos, enemy *e)
{
  for(int i = 0; i < 20; ++i)
  {
    enemy *Enemy = &e[i];
    if(!Enemy->alive || !Enemy->health) continue;
    vec2 distance = Sub(Enemy->pos, pos);
    float distanceSq = dot(distance, distance);
    float rangeSq = 100 * 100;
    if(distanceSq < rangeSq)
    {
      Enemy->health -= 1;
      if(Enemy->health == 0) Enemy->alive = 0;
    }
  }
}

static int count;
static void Box(vec2 data, vec2 *store, int width, int height)
{
  int dx[] = {0, 1, 1, 0, 0, 1};
  int dy[] = {0, 0, 1, 0, 1, 1};
  for(size_t i = 0; i < 6; ++i, ++count)
    store[i] = Vec2( data.x + dx[i] * width, data.y + dy[i] * height);
}

static void reset_game(game *Game)
{
  Game->lives = 5;
  for(int i = 0; i < 20; ++i)
    Game->enemyList[i] = (enemy){}; 
  enemyListIndex = 0;
  accumulator = 0;
  cooldown = 0;
}

static void process_input()
{
  printf("keypress\n");
}

int main()
{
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
  const vec2 enemyWaypoints[] = {
    {   0.0f,  30.0f }, // 0: Entrance (top-left edge)
    { 150.0f,  30.0f }, // 1: Move right
    { 150.0f, 460.0f }, // 2: Drop down (safe 80px margin from bottom)
    { 380.0f, 460.0f }, // 3: Move right
    { 380.0f, 100.0f }, // 4: Move up (safe 100px margin from top)
    { 620.0f, 100.0f }, // 5: Move right
    { 620.0f, 460.0f }, // 6: Drop down
    { 820.0f, 460.0f }, // 7: Move right
    { 820.0f, 520.0f }, // 8: Drop to bottom edge (safe 140px from right edge)
    { 940.0f, 520.0f }  // 9: Exit (bottom-right corner)
  };

  const vec2 tower = Vec2(120.0f, 430.0f);
  size_t targetcount = arraycount(enemyWaypoints);

  enemy enemyList[20] = {};
  size_t enemyListCount = arraycount(enemyList);
  vec2 vertices[targetcount * 20 * 6] = {};
  game Game = {};
  Game.enemyList = enemyList;
  Game.waypointList = enemyWaypoints;
  Game.lives = 1;

  load_gl();
  GLuint vbo, vao;
  GenBuffers(1, &vbo);
  BindBuffer(GL_ARRAY_BUFFER, vbo);
  GenVertexArrays(1, &vao);
  BindVertexArray(vao);
  EnableVertexAttribArray(0);
  VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vec2), (void *)0);
  GLuint shader = BuildProgram("vertexShader.glsl", "fragmentShader.glsl");
  UseProgram(shader);

  int running = 1;
  int gameWidth = 960, gameHeight = 540;
  Uint64 last = SDL_GetPerformanceCounter();
  while(running)
  {
    printf("count: %d\n", count);
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
      if(event.type == SDL_KEYDOWN && event.keysym.sym == SDLK_r) reset_game(&Game);
      if(event.type == SDL_KEYDOWN && event.keysym.sym == SDLK_ESCAPE) running = 0;
      if(event.type == SDL_QUIT) running = 0;
    }
    int w, h;
    SDL_GL_GetDrawableSize(window, &w, &h);
    float scalex = (float)w / (float)gameWidth;
    float scaley = (float)h / (float)gameHeight;
    float scale = scalex;
    if(scaley < scalex)
      scale = scaley;
    int width = (int)((float)gameWidth* scale + 0.5);
    int height = (int)((float)gameHeight* scale + 0.5);
    int x = (w - width) * 0.5, y = (h - height) * 0.5;
    glViewport(x, y, width, height);

    Uint64 now = SDL_GetPerformanceCounter();
    float dt = (float)(now - last) / SDL_GetPerformanceFrequency();
    last = now;
    accumulator += dt;
    cooldown -= dt;

    glClearColor(0.213, 0.213, 0.213, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_SCISSOR_TEST);
    glScissor(x, y, width, height);
    glClearColor(0.69, 0.69, 0.69, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);

    // start_game(&Game);
    spawn_enemy(&Game);
    update_enemy(&Game, enemyListCount, enemyWaypoints, targetcount, dt);
    if(cooldown <= 0.0f)
    {
      tower_hit(tower, Game.enemyList);
      cooldown += .1f;
    }
    printf("Lives: %d\n", Game.lives);
    count = 0;
    for(size_t i = 0; i < targetcount; ++i)
    {
      Box(Vec2(enemyWaypoints[i].x - 15, enemyWaypoints[i].y - 15), &vertices[count], 30, 30);
    }
    for(int i = 0; i < 20; i++)
    {
      if(!enemyList[i].alive) continue;
      Box(enemyList[i].pos, &vertices[count], 20, 20);
    }
    //tower
    Box(tower, &vertices[count], 10,10);

    BufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glDrawArrays(GL_TRIANGLES, 0, count);

    SDL_GL_SwapWindow(window);
    if(!vsync) SDL_Delay(16);
  }
  BindBuffer(GL_ARRAY_BUFFER, 0);
  BindVertexArray(vao);
  SDL_GL_DeleteContext(context);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0; 
}
