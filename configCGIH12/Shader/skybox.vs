#version 330 core
layout (location = 0) in vec3 aPos;
out vec3 WorldPos;
uniform mat4 projection;
uniform mat4 view;

void main() {
    WorldPos = aPos;
    // Eliminamos la traslación para que el fondo siempre esté centrado en la cámara
    mat4 rotView = mat4(mat3(view)); 
    vec4 clipPos = projection * rotView * vec4(WorldPos, 1.0);
    gl_Position = clipPos.xyww; // Esto asegura que el skybox esté detrás de todo
}