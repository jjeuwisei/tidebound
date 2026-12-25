#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_opengl.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdint.h>

#define arraycount(value) sizeof(value) / sizeof((value)[0])
#define assert(expression) if(!(expression)) {__builtin_trap();}
#define min(A, B) ((A) < (B) ? A : B)

#include "load.h"
#include "shader.h"
#include "math.h"

typedef uint32_t u32;

static const int gameWidth = 960;
static const int gameHeight = 540;
static const int tile_x = gameWidth / 30;
static const int tile_y = gameHeight / 30;
typedef struct
{
  float x, y;
} vec2;
typedef struct
{
  float x, y, z;
} vec3;
typedef struct
{
  vec2 pos;
  vec3 color;
} vertices;
typedef struct
{
  vec2 pos;
  vec2 uv;
} sprite_vertices;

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
static float cooldown = .2f;
static int spawn_enemy(game *Game, int count)
{
  enemy *Enemy = Game->enemyList;
  int vcount = count;
  if(enemyListIndex == 20) return vcount;
  if(accumulator >= .5f) 
  {
    Enemy[enemyListIndex] = (enemy){Game->waypointList[0], 200.0f, 1, 1, 2};
    accumulator -= .5f;
    enemyListIndex++;
    vcount += 1;
  }
  return vcount;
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
  float closest = 100000;
  int closestIndex = 0;
    float rangeSq = 100 * 100;
  for(int i = 0; i < 20; ++i)
  {
    enemy *Enemy = &e[i];
    if(!Enemy->alive || !Enemy->health) continue;
    vec2 distance = Sub(Enemy->pos, pos);
    float length = dot(distance, distance);
    if(length < closest)
    {
      closest = length;
      closestIndex = i;
    }    
  }
  if(closest < rangeSq)
  {
    e[closestIndex].health -= 1;
    if(e[closestIndex].health == 0) e[closestIndex].alive  = 0;
  }
}

// static void set_map(vec2 pos, int *tileMap, Data unit)
// {
//   int x = pos.x * 30;
//   int y = pos.y * 30;
//   Uint color;
//   switch(unit)
//   {
//     case Cells:
//       color = 0xFF0000FF;
//       break;
//     case Tower:
//       color = 0xFF00FF00;
//       break;
//     case Enemy:
//       color = 0xFFFF0000;
//       break;
//     default:
//       break;
//   }
//   tileMap[y][x] = color;
// }
//
static const int TILE = 30;
enum
{
  GAME_WIDTH = 960,
  GAME_HEIGHT = 540,
  ROWS = GAME_WIDTH / TILE,
  COLS = GAME_HEIGHT / TILE,
} Data;

static int Box(vec2 data, vertices *store, int width, int height, int count, vec3 color)
{
  int vcount = count;
  int dx[] = {0, 1, 1, 0, 0, 1};
  int dy[] = {0, 0, 1, 0, 1, 1};
  for(size_t i = 0; i < 6; ++i, ++vcount)
  {
    store[i].pos = Vec2(data.x + dx[i] * width, data.y + dy[i] * height);
    store[i].color = color;
    // set_map(store[i], tileMap, unit);
  }
  return vcount;
}

static void reset_game(game *Game)
{
  Game->lives = 5;
  for(int i = 0; i < 20; ++i)
    Game->enemyList[i] = (enemy){}; 
  enemyListIndex = 0;
  accumulator = 0;
  cooldown = .2f;
}

static void process_input()
{
  printf("keypress\n");
}

static int draw_path
(const vec2 *waypoints, vertices *store, int waypointsCount, int width, int count,
    vec3 color)
{
  vec2 first;
  vec2 second;
  vec2 displacement;
  int halfWidth = width * 0.5;
  int write = 0;
  for(int i = 0; i + 1 < waypointsCount; ++i)
  {
    first = waypoints[i];
    second = waypoints[i + 1];
    displacement = Sub(second, first);
    float lengthSq = dot(displacement, displacement);
    if(lengthSq <= 0.0001f) continue;
    vec2 perpendicular = Vec2(-displacement.y, displacement.x);
    vec2 norm = normalize(perpendicular);
    vec2 offset = Mul(norm, halfWidth);
    
    vec2 p0 = Add(first, offset);
    vec2 p1 = Sub(first, offset);
    vec2 p2 = Sub(second, offset);
    vec2 p3 = Add(second, offset);

    store[write++] = (vertices){p0, color};
    store[write++] = (vertices){p1, color};
    store[write++] = (vertices){p2, color};
    store[write++] = (vertices){p0, color};
    store[write++] = (vertices){p2, color};
    store[write++] = (vertices){p3, color};
  }
  return count + write;
}

static int Sprite_Quad(vec2 position, sprite_vertices *store, vec2 UvMin, vec2 UvMax, 
    int width, int height, int count)
{
  vec2 p0 = position;
  vec2 p1 = Vec2(position.x + width, position.y);
  vec2 p2 = Vec2(position.x + width, position.y + height);
  vec2 p3 = Vec2(position.x, position.y + height);
  
  vec2 uv0 = UvMin;
  vec2 uv1 = Vec2(UvMax.x, UvMin.y);
  vec2 uv2 = UvMax;
  vec2 uv3 = Vec2(UvMin.x, UvMax.y);

  vec2 pos[] = {p0, p1, p2, p0, p2, p3};
  vec2 uv[] = {uv0, uv1, uv2, uv0, uv2, uv3};

  for(int i = 0; i < 6; ++i)
  {
    store[count] = (sprite_vertices) {pos[i], uv[i]};
    ++count;
  }
  return count;
}

static void Draw_Sprite_Batch(GLuint vbo, GLuint vao, GLuint texture, 
    GLuint program, const sprite_vertices *spritevertices, int spritecount)
{
  BindBuffer(GL_ARRAY_BUFFER, vbo);
  BufferData(GL_ARRAY_BUFFER, spritecount * sizeof(sprite_vertices), spritevertices, 
      GL_DYNAMIC_DRAW);
  BindVertexArray(vao);
  UseProgram(program);

  glBindTexture(GL_TEXTURE_2D, texture);
  glDrawArrays(GL_TRIANGLES, 0, spritecount);
}

static int Draw_Textured_Path(const vec2 *waypoints, int waypointscount, 
    sprite_vertices *store, int width, int repeatlength, int spritecount)
{
  float halfWidth = width * 0.5f;
  float DistanceAlongPath = 0.0f;
  for(int i = 0; i + 1 < waypointscount; ++i)
  {
    vec2 first = waypoints[i];
    vec2 second = waypoints[i + 1];
    vec2 displacement = Sub(second, first);
    float lengthSq = dot(displacement, displacement);
    if(lengthSq <= 0.0001f) continue;
    float SegmentLength = sqrtf(lengthSq);

    vec2 perpendicular = Vec2(-displacement.y, displacement.x);
    vec2 norm = normalize(perpendicular);
    vec2 offset = Mul(norm, halfWidth);
    
    vec2 p0 = Add(first, offset);
    vec2 p1 = Sub(first, offset);
    vec2 p2 = Sub(second, offset);
    vec2 p3 = Add(second, offset);

    float v0 = DistanceAlongPath / repeatlength;
    float v1 = (DistanceAlongPath + SegmentLength) / repeatlength;
    store[spritecount++] = (sprite_vertices){p0, Vec2(0, v0)};
    store[spritecount++] = (sprite_vertices){p1, Vec2(1, v0)};
    store[spritecount++] = (sprite_vertices){p2, Vec2(1, v1)};
    store[spritecount++] = (sprite_vertices){p0, Vec2(0, v0)};
    store[spritecount++] = (sprite_vertices){p2, Vec2(1, v1)};
    store[spritecount++] = (sprite_vertices){p3, Vec2(0, v1)};
    
    DistanceAlongPath += SegmentLength;
  }
  return spritecount;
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
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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
  int waypointsCount = arraycount(enemyWaypoints);

  const vec2 tower = Vec2(120.0f, 430.0f);

  enemy enemyList[20] = {};
  size_t enemyListCount = arraycount(enemyList);

  vertices vertex[2048 * 6] = {};
  sprite_vertices SpriteVertices[2048 * 6] = {};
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
  VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vertices), (void *)0);
  EnableVertexAttribArray(1);
  VertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(vertices), 
      (void *)(offsetof(vertices, color)));
  GLuint shader = BuildProgram("vertexShader.glsl", "fragmentShader.glsl");

  GLuint SpriteVbo, SpriteVao;
  GenBuffers(1, &SpriteVbo);
  BindBuffer(GL_ARRAY_BUFFER, SpriteVbo);
  GenVertexArrays(1, &SpriteVao);
  BindVertexArray(SpriteVao);
  EnableVertexAttribArray(0);
  VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(sprite_vertices), 
      (void *)0);
  EnableVertexAttribArray(1);
  VertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(sprite_vertices), 
      (void *)(offsetof(sprite_vertices, uv)));

  GLuint SpriteShader = BuildProgram("spritevertex.glsl", "spritefragment.glsl");
  UseProgram(SpriteShader);
  if((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) != IMG_INIT_PNG)
  {
      fprintf(stderr, "PNG initialization failed: %s\n", IMG_GetError());
      return 1;
  }
  GLuint TextureEnemy = Load_Texture("./assets/enemy2.png");
  GLuint TextureTower = Load_Texture("./assets/tower.png"); 
  GLuint TextureGround = Load_Texture("./assets/ground.png");
  GLuint TexturePath = Load_Texture("./assets/path.png");
  Uniform1i(GetUniformLocation(SpriteShader, "SpriteTexture"), 0);

  int running = 1;
  Uint64 last = SDL_GetPerformanceCounter();
  while(running)
  {
    // printf("count: %d\n", count);
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
      if(event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_r) reset_game(&Game);
      if(event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) running = 0;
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

#if DEBUG_BUILD
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, y, width, height);
    glClearColor(0.69, 0.69, 0.69, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
#endif

    int count = 0;
    // start_game(&Game);
    spawn_enemy(&Game, count);
    update_enemy(&Game, enemyListCount, enemyWaypoints, waypointsCount, dt);
    if(cooldown <= 0.0f)
    {
      tower_hit(tower, Game.enemyList);
      cooldown += .2f;
    }

    int SpriteCount = 0;
    for(int y = 0; y < tile_y; ++y)
    {
      for(int x = 0; x < tile_x; ++x)
      {
        SpriteCount = Sprite_Quad(Vec2(x * TILE, y * TILE), SpriteVertices, 
            Vec2(0, 0), Vec2(1, 1), TILE, TILE, SpriteCount);
      }
    }
    Draw_Sprite_Batch(SpriteVao, SpriteVbo, TextureGround, SpriteShader, 
        SpriteVertices, SpriteCount);

    SpriteCount = 0;
    SpriteCount = Draw_Textured_Path(enemyWaypoints, waypointsCount, 
        SpriteVertices, TILE, TILE, SpriteCount);
    Draw_Sprite_Batch(SpriteVao, SpriteVbo, TexturePath, SpriteShader, 
        SpriteVertices, SpriteCount);
//     for(size_t i = 0; i < waypointsCount; ++i)
//     {
//       count = Box(Vec2(enemyWaypoints[i].x - 15,enemyWaypoints[i].y - 15), &vertex[count], 30, 30, count, (vec3){1.0f, 1.0f, 0.0f});
//     }
//
// #if DEBUG_BUILD
//     for(int i = 0; i < 20; i++)
//     {
//       if(!enemyList[i].alive) continue;
//       count = Box(enemyList[i].pos, &vertex[count], 20, 20, count, (vec3){1.0f, 0.0f, 0.0f});
//     }
// #endif
//     //tower
//
//     BindVertexArray(vao);
//     BindBuffer(GL_ARRAY_BUFFER, vbo);
//     BufferData(GL_ARRAY_BUFFER, count * sizeof(vertices), vertex, GL_DYNAMIC_DRAW);
//     UseProgram(shader);
//     glDrawArrays(GL_TRIANGLES, 0, count);
//
    SpriteCount = 0;
    for(int i = 0; i < enemyListCount; ++i)
    {
      if(!enemyList[i].alive) continue;
      SpriteCount = Sprite_Quad(Vec2(enemyList[i].pos.x - 12, 
            enemyList[i].pos.y - 12), SpriteVertices, Vec2(0,0), 
          Vec2(1,1), 24, 24, SpriteCount);
    }
    Draw_Sprite_Batch(SpriteVao, SpriteVbo, TextureEnemy, SpriteShader, SpriteVertices, SpriteCount);

    SpriteCount = 0;
    SpriteCount = Sprite_Quad(Vec2(tower.x - 15, tower.y - 15), SpriteVertices,
        Vec2(0,0), Vec2(1,1), 30, 30, SpriteCount);
    Draw_Sprite_Batch(SpriteVao, SpriteVbo, TextureTower, SpriteShader, SpriteVertices, SpriteCount);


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
