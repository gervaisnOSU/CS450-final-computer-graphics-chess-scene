#version 410 core

in vec3 fragPos;
in vec3 normal;
in vec2 texCoord;

layout(std140) uniform LightBlock {
    vec3 lightPosition;
    float pad0;

    vec3 lightAmbient;
    float pad1;

    vec3 lightDiffuse;
    float pad2;

    vec3 lightSpecular;
    float pad3;

    vec3 lightAttenuation;
    float pad4;
};

uniform vec3 uObjectColor;
uniform float uShininess;
uniform sampler2D uTex;
uniform int useTexture;
uniform float uTime;

out vec4 FragColor;

void main()
{
    float constant = lightAttenuation.x;
    float linear = lightAttenuation.y;
    float quadratic = lightAttenuation.z;

    float distance = length(lightPosition - fragPos);
    float attenuation =
        1.0f /
        (constant +
         linear * distance +
         quadratic * distance * distance);

    vec3 N = normalize(normal);
    vec3 L = normalize(lightPosition - fragPos);
    vec3 V = normalize(-fragPos);
    vec3 H = normalize(L + V);

    vec3 ambient = lightAmbient;
    vec3 diffuse =
        max(dot(N, L), 0.0) *
        lightDiffuse *
        attenuation;

    vec3 specular =
        pow(max(dot(N, H), 0.0), uShininess) *
        lightSpecular *
        attenuation;

    vec3 lightingColor =
        (ambient + diffuse + specular) *
        uObjectColor;

    if (useTexture == 1)
    {
        vec2 speed1 = vec2(0.01, 0.008) * uTime;
        vec2 speed2 = vec2(-0.007, 0.012) * uTime;

        vec2 distort1 =
            vec2(
                sin(texCoord.y * 10.0 + uTime * 0.5),
                cos(texCoord.x * 10.0 + uTime * 0.4)
            ) * 0.015;

        vec2 coord1 = texCoord + speed1 + distort1;

        vec2 distort2 =
            vec2(
                cos(texCoord.y * 14.0 - uTime * 0.3),
                sin(texCoord.x * 12.0 + uTime * 0.6)
            ) * 0.012;

        vec2 coord2 = texCoord + speed2 + distort2;

        vec3 texLayer1 = texture(uTex, coord1).rgb;
        vec3 texLayer2 = texture(uTex, coord2).rgb;

        vec3 blendedTex = texLayer1 * texLayer2 * 2.0;

        lightingColor *= blendedTex;
    }

    FragColor = vec4(lightingColor, 1.0);
}