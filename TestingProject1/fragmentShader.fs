#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 viewPos;
uniform vec3 objectColor;
uniform vec3 emissiveColor;

// Light Properties
uniform vec3 lightDir;     // Directional Light
uniform vec3 pointLightPos[2]; // Multiple Point Lights
uniform vec3 spotLightPos;
uniform vec3 spotLightDir;

uniform vec3 lightColor;

// Toggles (1=On, 0=Off)
uniform bool enableDirLight;   // Key 1
uniform bool enablePointLight; // Key 2
uniform bool enableSpotLight;  // Key 3
uniform bool enableAmbient;    // Key 5
uniform bool enableDiffuse;    // Key 6
uniform bool enableSpecular;   // Key 7

// Function Prototypes
vec3 CalcDirLight(vec3 direction, vec3 normal, vec3 viewDir);
vec3 CalcPointLight(vec3 position, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(vec3 position, vec3 direction, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 result = vec3(0.0);

    // 1. Directional Light
    if(enableDirLight)
        result += CalcDirLight(lightDir, norm, viewDir);

    // 2. Point Lights (2?? ????)
    if(enablePointLight) {
        for(int i = 0; i < 2; i++)
            result += CalcPointLight(pointLightPos[i], norm, FragPos, viewDir);
    }

    // 3. Spot Light
    if(enableSpotLight)
        result += CalcSpotLight(spotLightPos, spotLightDir, norm, FragPos, viewDir);

    // Emissive Light
    result += emissiveColor;

    // ?????? ????? (??? ?? ???? ?? ???? ?????? ??? ????? ???? ???)
    if(result == vec3(0.0) && !enableAmbient) result = objectColor * 0.05;

    FragColor = vec4(result * objectColor, 1.0);
}

vec3 CalcDirLight(vec3 direction, vec3 normal, vec3 viewDir) {
    vec3 lightDir = normalize(-direction);
    // Ambient
    float ambientStrength = enableAmbient ? 0.2 : 0.0;
    vec3 ambient = ambientStrength * lightColor;
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = (enableDiffuse ? diff : 0.0) * lightColor;
    // Specular
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = (enableSpecular ? spec : 0.0) * lightColor;
    
    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(vec3 position, vec3 normal, vec3 fragPos, vec3 viewDir) {
    vec3 lightDir = normalize(position - fragPos);
    // Attenuation
    float distance = length(position - fragPos);
    float attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * (distance * distance));
    
    // Ambient
    float ambientStrength = enableAmbient ? 0.2 : 0.0;
    vec3 ambient = ambientStrength * lightColor;
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = (enableDiffuse ? diff : 0.0) * lightColor;
    // Specular
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = (enableSpecular ? spec : 0.0) * lightColor;

    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(vec3 position, vec3 direction, vec3 normal, vec3 fragPos, vec3 viewDir) {
    vec3 lightDir = normalize(position - fragPos);
    // Spotlight (Soft edges)
    float theta = dot(lightDir, normalize(-direction));
    float cutOff = cos(radians(12.5));
    float outerCutOff = cos(radians(12.5));
    float epsilon = cutOff - outerCutOff;
    float intensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);

    // Ambient
    float ambientStrength = enableAmbient ? 0.1 : 0.0;
    vec3 ambient = ambientStrength * lightColor;
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = (enableDiffuse ? diff : 0.0) * lightColor;
    // Specular
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = (enableSpecular ? spec : 0.0) * lightColor;

    return (ambient + diffuse + specular) * intensity;
}