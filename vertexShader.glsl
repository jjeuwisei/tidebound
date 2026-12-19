#version 330 core
layout(location = 0) in vec2 pos;

void main()
{
  gl_Position = vec4((pos.x + 99)/ 480 - 1,
      1.0 - (pos.y + 99)/ 270, 0.0, 1.0);
  // gl_Position = vec4(pos, 0.0, 1.0);
}
