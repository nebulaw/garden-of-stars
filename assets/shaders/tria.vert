#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 vertexColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat4 uTransform;

void main() {
  gl_Position = uProjection * uView * uModel * uTransform * vec4(aPos, 1.0);
  vertexColor = aColor;
}

