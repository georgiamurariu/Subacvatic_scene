#version 410 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 FragColor;
uniform sampler2D diffuseTexture;
uniform int useTexture;
uniform vec3 viewPos;
uniform vec3 dirLightDir;
uniform vec3 dirLightColor;
uniform float ambientStrength;
uniform vec3 pointLightPos;
uniform vec3 pointLightColor;
uniform vec3 spotDir;
uniform float cutOff;
uniform float outerCutOff;
uniform float constant;
uniform float linear;
uniform float quadratic;
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;
uniform int isWater;
uniform float waterAlpha;
in vec4 FragPosLightSpace;
uniform sampler2D shadowMap;
uniform vec3 shipLightPos;
uniform vec3 shipLightColor;
uniform float shipConstant;
uniform float shipLinear;
uniform float shipQuadratic;
uniform bool useFlatShading;
uniform float clipHeight;

float ShadowCalculation(vec4 fragPosLightSpace)
{
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;

    if (projCoords.x < 0.0 || projCoords.x > 1.0 ||
        projCoords.y < 0.0 || projCoords.y > 1.0 ||
        projCoords.z > 1.0)
        return 0.0;

    float closestDepth = texture(shadowMap, projCoords.xy).r;
    float currentDepth = projCoords.z;

    float bias = max(0.005 * (1.0 - dot(normalize(Normal),
                        normalize(-dirLightDir))), 0.0005);

    float shadow = currentDepth - bias > closestDepth ? 1.0 : 0.0;
    return shadow;
}

void main()
{
 if (FragPos.y < clipHeight && isWater == 0)
        discard;
    vec3 norm;
    if (useFlatShading) {
        norm = normalize(cross(dFdx(FragPos), dFdy(FragPos)));
    } else {
        norm = normalize(Normal);
    }


    vec3 baseColor = (useTexture == 1)
        ? texture(diffuseTexture, TexCoords).rgb
        : vec3(1.0);

    vec3 ambient = ambientStrength * baseColor;

    vec3 sunDir = normalize(-dirLightDir);
    float sunDiff = max(dot(norm, sunDir), 0.0);
    vec3 sunLight = sunDiff * dirLightColor * baseColor;

    vec3 spotLightDir = normalize(pointLightPos - FragPos);

    float theta = dot(spotLightDir, normalize(spotDir));

    float epsilon = cutOff - outerCutOff;
    float intensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);

    float diff = max(dot(norm, spotLightDir), 0.0);

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-spotLightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    float dist = length(pointLightPos - FragPos);
    float attenuation =
        1.0 / (constant + linear * dist + quadratic * dist * dist);

    float power = 3.0;

    vec3 spotLight =
        (diff + spec) * pointLightColor * attenuation * intensity * power;

float shadow = ShadowCalculation(FragPosLightSpace);

float distToCamera = length(viewPos - FragPos);
if (distToCamera > 60.0)
{
    shadow = 0.0;
}

float shadowFactor = 1.0 - shadow;

vec3 litColor =
    ambient * mix(0.4, 1.0, shadowFactor) +
    shadowFactor * sunLight +
    spotLight;

    float fogDist = length(viewPos - FragPos);
    float fogFactor = clamp((fogEnd - fogDist) / (fogEnd - fogStart), 0.0, 1.0);
    vec3 finalColor = mix(fogColor, litColor, fogFactor);

    float alpha = (isWater == 1) ? waterAlpha : 1.0;
    FragColor = vec4(finalColor, alpha);
}
