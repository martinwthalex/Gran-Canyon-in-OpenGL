#version 330 core

in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

out vec4 FragColor;

uniform sampler2D uDiffuse;

// Luz direccional (dirección HACIA donde apunta la luz)
uniform vec3 uLightDir;      // ejemplo: normalize(vec3(-0.3,-1.0,-0.2))
uniform vec3 uLightColor;    // ejemplo: vec3(1.0)

// Cámara
uniform vec3 uCameraPos;

// Material
uniform float uAmbient = 0.18;
uniform float uSpecularStrength = 0.35;
uniform float uShininess = 32.0;

void main()
{
    vec3 albedo = texture(uDiffuse, vUV).rgb;

    vec3 N = normalize(vNormal);
    vec3 L = normalize(-uLightDir);               // hacia la luz
    vec3 V = normalize(uCameraPos - vWorldPos);   // hacia cámara

    // Diffuse
    float ndl = max(dot(N, L), 0.0);

    // Blinn-Phong specular
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), uShininess);

    vec3 ambient  = albedo * uAmbient;
    vec3 diffuse  = albedo * ndl;
    vec3 specular = uSpecularStrength * spec * uLightColor;

    vec3 color = ambient + diffuse + specular;

    FragColor = vec4(color, 1.0);
}


