#version 330 core
struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct Light
{
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight
{
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 color;

uniform vec3 viewPos;
uniform Material material;
uniform Light light;
uniform Light light2;
uniform SpotLight spotlight;
uniform sampler2D texture_diffuse1;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    // --- LUZ 1 ---
    vec3 ambient = light.ambient * material.diffuse;
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * material.diffuse;
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * (spec * material.specular);

    // --- LUZ 2 ---
    vec3 ambient2 = light2.ambient * material.diffuse;
    lightDir = normalize(light2.position - FragPos);
    diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse2 = light2.diffuse * diff * material.diffuse;
    reflectDir = reflect(-lightDir, norm);
    spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular2 = light2.specular * (spec * material.specular);

    // --- SPOTLIGHT (Linterna Construcción) ---
    vec3 spotLightDir = normalize(spotlight.position - FragPos);
    float theta = dot(spotLightDir, normalize(-spotlight.direction));
    float epsilon = spotlight.cutOff - spotlight.outerCutOff;
    float intensity = clamp((theta - spotlight.outerCutOff) / epsilon, 0.0, 1.0);

    float distance = length(spotlight.position - FragPos);
    float attenuation = 1.0 / (spotlight.constant + spotlight.linear * distance + spotlight.quadratic * (distance * distance));

    vec3 ambientSpot = spotlight.ambient * material.diffuse;
    diff = max(dot(norm, spotLightDir), 0.0);
    vec3 diffuseSpot = spotlight.diffuse * diff * material.diffuse * intensity * attenuation;
    reflectDir = reflect(-spotLightDir, norm);
    spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specularSpot = spotlight.specular * (spec * material.specular) * intensity * attenuation;

    // --- RESULTADO FINAL ---
    vec3 result = ambient + diffuse + specular
                + ambient2 + diffuse2 + specular2
                + ambientSpot + diffuseSpot + specularSpot;

    vec2 uvRepetidas = TexCoords * vec2(4.0, 4.0);
    color = vec4(result, 1.0f) * texture(texture_diffuse1, uvRepetidas);
}