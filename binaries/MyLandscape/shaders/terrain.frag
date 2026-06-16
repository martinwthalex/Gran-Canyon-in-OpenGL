#version 330 core

in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

out vec4 FragColor;

uniform sampler2D uDiffuse;

// Direccion hacia donde apunta la luz

uniform vec3 uLightDir;
uniform vec3 uLightColor;

// Posicion de la camara

uniform vec3 uCameraPos;

// Parametros del material

uniform float uAmbient = 0.18;
uniform float uSpecularStrength = 0.35;
uniform float uShininess = 32.0;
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

    float ndl = max(dot(N, L), 0.0);

    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), uShininess);

    vec3 ambient = albedo * uAmbient;
    vec3 diffuse = albedo * ndl * uLightColor;
    vec3 specular =
        uSpecularStrength * spec * uLightColor * step(0.0001, ndl);

    vec3 color = apply_fog(ambient + diffuse + specular);
    FragColor = vec4(color, 1.0);
}
