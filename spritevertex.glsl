#version 330 core
layout(location = 0) in vec2 pos;
layout(location = 1) in vec2 uv;

out vec2 uvOut;

void main()
{
  vec2 gameRes = vec2(960.0f, 540.0f);
  vec2 normalized = pos / gameRes;
  vec2 ndc = normalized * 2.0 - 1.0;
  ndc.y = -ndc.y;

  uvOut = uv;
  gl_Position = vec4(ndc, 0.0, 1.0);
}
