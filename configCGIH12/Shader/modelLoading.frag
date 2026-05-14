#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec3 Normal;

uniform sampler2D texture_diffuse1;

uniform vec3 spotPos;
uniform vec3 spotDir;
uniform float spotCutOff;
uniform float spotOuterCutOff;
uniform vec3 spotDiffuse;
uniform float spotConstant;
uniform float spotLinear;
uniform float spotQuadratic;

uniform float ambientStrength;

void main()
{
    vec4 texColor = texture(texture_diffuse1, TexCoords);
    if(texColor.a < 0.1)
        discard;

    // Ambiental visible
    vec3 ambient = ambientStrength * texColor.rgb;

    // Spotlight
    vec3 lightDir = normalize(spotPos - FragPos);
    float theta = dot(lightDir, normalize(-spotDir));
    float epsilon = spotCutOff - spotOuterCutOff;
    float intensity = clamp((theta - spotOuterCutOff) / epsilon, 0.0, 1.0);

    float distance = length(spotPos - FragPos);
    float attenuation = 1.0 / (spotConstant + spotLinear * distance + spotQuadratic * (distance * distance));

    // Limitar atenuación para que no llegue tan lejos
    attenuation = min(attenuation, 1.0);

    float diff = max(dot(normalize(Normal), lightDir), 0.0);
    float lightFactor = mix(0.3, 1.0, diff);

    vec3 diffuse = intensity * attenuation * lightFactor * spotDiffuse * texColor.rgb;

    // El ambient se suma SIEMPRE, independiente de la spotlight
    FragColor = vec4(ambient + diffuse, texColor.a);
}