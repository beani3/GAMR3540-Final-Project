#version 460 core

// Struct for Vertex GPU-side
struct Vertex {
	vec4 colour;
	vec2 position;
	vec2 uv;
};

// Buffers
layout (std430, binding = 0) readonly buffer vertexSSBO {
	Vertex vertices[];
};


// Outs
out vec4 aCol;

void main() {
	vec2 pos = vertices[gl_VertexID].position;
	aCol = vertices[gl_VertexID].colour;
	gl_Position = vec4(pos, 1.0, 1.0);
}