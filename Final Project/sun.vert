#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

layout(std140) uniform Camera {
    mat4 uV;
    mat4 uP;
};

uniform mat4 uM;
uniform float uTime;

out vec3 fragPos;
out vec3 normal;
out vec2 texCoord;

void main()
{
    mat4 mv = uV * uM;

    fragPos = vec3(mv * vec4(aPos, 1.0));

    mat3 n = mat3(transpose(inverse(mv)));

    normal = n * -aNormal;

    texCoord = aTexCoord;

    gl_Position = uP * mv * vec4(aPos, 1.0);
}