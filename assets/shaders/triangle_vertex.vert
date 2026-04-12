#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec4 vertexColor;
out vec4 vertexPos;

uniform float offset;

void main() {
  gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
  vertexColor = vec4(aColor, 1.0);
  vertexPos = gl_Position;
}
