#version 330 core

in vec2 uvOut;
uniform sampler2D SpriteTexture;
out vec4 fragColor;

void main()
{
  fragColor = texture(SpriteTexture, uvOut);
}
