#version 460 core

// Struct for Vertex GPU-side
struct Vertex {
	vec4 colour;
	vec2 position;
	vec2 uv;
	uint64_t texHandle;
};

// Buffers
layout (std430, binding = 0) readonly buffer vertexSSBO {
	Vertex vertices[];
};

void main() {
	vec2 pos = vertices[gl_VertexID].position;
	gl_Position = vec4(pos, 0.0, 1.0);
}