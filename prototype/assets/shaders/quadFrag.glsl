#version 460 core

out vec4 Colour;

void main() {
	vec3 col = vec3(0.0, 0.0, 1.0);
	Colour = vec4(col, 1.0);
}