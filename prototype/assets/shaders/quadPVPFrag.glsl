#version 460 core 

layout (location = 0) out vec4 fragColor;

in vec4 aCol;

void main() {
	fragColor = aCol;
}