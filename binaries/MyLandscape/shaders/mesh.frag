#version 330 core

in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

out vec4 FragColor;

uniform sampler2D uDiffuse;
uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform vec3 uCameraPos;
uniform float uAmbient = 0.18;
uniform float uSpecularStrength = 0.2;
uniform float uShininess = 16.0;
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
    vec3 albedo = texture(uDiffuse, vUV).rgb;
    vec3 N = normalize(vNormal);
    vec3 L = normalize(-uLightDir);
    vec3 V = normalize(uCameraPos - vWorldPos);
    vec3 H = normalize(L + V);

    float diffuse_factor = max(dot(N, L), 0.0);
    float specular_factor =
        pow(max(dot(N, H), 0.0), uShininess) *
        step(0.0001, diffuse_factor);

    vec3 ambient = albedo * uAmbient;
    vec3 diffuse = albedo * diffuse_factor * uLightColor;
    vec3 specular =
        uSpecularStrength * specular_factor * uLightColor;

    FragColor = vec4(apply_fog(ambient + diffuse + specular), 1.0);
}
