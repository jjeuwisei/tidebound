#version 330 core
layout(location = 0) in vec2 pos;

void main()
{
  vec2 gameRes = vec2(960.0f, 540.0f);
  vec2 normalized = pos / gameRes;
  vec2 ndc = normalized * 2.0 - 1.0;
  ndc.y = -ndc.y;

  gl_Position = vec4(ndc, 0.0, 1.0);
}
