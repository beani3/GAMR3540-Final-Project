#version 460 core

#extension GL_ARB_bindless_texture : require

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

layout (std140, binding = 1) uniform b_camera2D {
	uniform mat4 view;
	uniform mat4 projection;
};

flat out uint64_t aTexHandle;
out vec2 aUV;

void main() {
	vec2 pos = vertices[gl_VertexID].position;
	aUV = vertices[gl_VertexID].uv;
	aTexHandle = vertices[gl_VertexID].texHandle;
	gl_Position = vec4(pos, 1.0, 1.0);
}