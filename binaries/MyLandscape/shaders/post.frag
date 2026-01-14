#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform sampler2D uScene;
uniform float uGamma = 2.2;
uniform float uVignetteStrength = 0.35; // 0..1

void main()
{
    vec3 color = texture(uScene, vUV).rgb;

    // Vignette
    vec2 p = vUV * 2.0 - 1.0;          // -1..1
    float r = dot(p, p);               // 0..2
    float vig = smoothstep(1.2, 0.2, r);
    color *= mix(1.0 - uVignetteStrength, 1.0, vig);

    // Gamma correction
    color = pow(max(color, 0.0), vec3(1.0 / uGamma));

    FragColor = vec4(color, 1.0);
}


