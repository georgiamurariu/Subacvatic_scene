#version 410 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;
out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 FragPosLightSpace;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float time;
uniform int isWater;
uniform float uvScale;
uniform int animateTail;
uniform mat4 lightSpaceTrMatrix;

void main()
{
    vec2 uv = aTexCoords;

    if (isWater == 1) {
        uv += vec2(time * 0.003, time * 0.002);
    }

    TexCoords = uv * uvScale;

    vec4 worldPos = model * vec4(aPos, 1.0);

    if (animateTail == 1) {
        float tailFactor = clamp((aPos.z + 1.0) / 2.0, 0.0, 1.0);

        float sway = sin(time * 4.0 + aPos.z * 6.0) * 0.15;
        sway *= tailFactor;

        worldPos.x += sway;
    }

    FragPos = worldPos.xyz;

    Normal = mat3(transpose(inverse(model))) * aNormal;
FragPosLightSpace = lightSpaceTrMatrix * worldPos;

    gl_Position = projection * view * worldPos;
}
