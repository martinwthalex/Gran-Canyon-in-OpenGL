#version 330 core

in vec2 vUV;
out vec4 FragColor;

uniform sampler2D uDiffuse;

uniform float uAlphaCutoff = 0.35;

void main()
{
    vec4 c = texture(uDiffuse, vUV);
    if (c.a < uAlphaCutoff) discard;   // clave
    FragColor = c;
}

