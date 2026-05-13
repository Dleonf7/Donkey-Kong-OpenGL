#version 330 core
out vec4 color;
in vec3 TexCoords;

uniform sampler2D skybox;

void main()
{
    // Matemáticas para envolver tu imagen 2D (fondo.png) alrededor de un cubo 3D
    vec3 norm = normalize(TexCoords);
    vec2 uv = vec2(atan(norm.z, norm.x) / (2.0 * 3.14159265) + 0.5, asin(norm.y) / 3.14159265 + 0.5);
    
    color = texture(skybox, uv);
}