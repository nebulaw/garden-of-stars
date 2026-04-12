#version 410 core

out vec4 FragColor;

in vec4 vertexColor;
in vec4 vertexPos;

void main() {
  FragColor = vertexColor;
}


