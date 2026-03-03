#version 330 core

layout(location = 0) in vec3 inPosition;
layout(location = 2) in vec2 inUV;

uniform mat4 uMVP;

out vec2 fragUV;

void main() {
    fragUV = inUV;
    gl_Position = uMVP * vec4(inPosition, 1.0);
}