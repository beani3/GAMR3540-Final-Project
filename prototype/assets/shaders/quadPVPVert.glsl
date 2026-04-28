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

layout (std140, binding = 0) uniform b_camera2D {
	uniform mat4 view;
	uniform mat4 projection;
};

// Outs
out vec4 aCol;

void main() {
	vec2 pos = vertices[gl_VertexID].position;
	aCol = vertices[gl_VertexID].colour;
	gl_Position = projection * view * vec4(pos, 1.0, 1.0);
}