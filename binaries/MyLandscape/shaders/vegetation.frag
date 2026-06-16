#version 330 core

in vec2 vUV;
in vec3 vWorldPos;
out vec4 FragColor;

uniform sampler2D uDiffuse;
uniform float uAlphaCutoff = 0.35;
uniform vec3 uCameraPos;
uniform vec3 uFogColor = vec3(0.72, 0.68, 0.58);
uniform float uFogStart = 45.0;
uniform float uFogEnd = 180.0;
uniform bool uFogEnabled = false;

vec3 apply_fog(vec3 color)
{
    if (!uFogEnabled)
        return color;

    float distance_to_camera = length(uCameraPos - vWorldPos);
    float fog_amount = smoothstep(uFogStart, uFogEnd, distance_to_camera);
    return mix(color, uFogColor, fog_amount);
}

void main()
{
    vec4 c = texture(uDiffuse, vUV);
    if (c.a < uAlphaCutoff) discard;
    FragColor = vec4(apply_fog(c.rgb), c.a);
}

