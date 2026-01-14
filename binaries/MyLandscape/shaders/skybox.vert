#version 330 core
layout(location = 0) in vec3 aPos;

out vec3 vTexDir;

uniform mat4 uView;
uniform mat4 uProj;

void main()
{
    vTexDir = vec3(aPos.x, -aPos.y, aPos.z);

    // Quitamos traslación de la vista para que el cubo "siga" a la cámara
    mat4 viewNoTranslate = mat4(mat3(uView));

    vec4 clip = uProj * viewNoTranslate * vec4(aPos, 1.0);
    gl_Position = clip.xyww; // fuerza profundidad al fondo
}



