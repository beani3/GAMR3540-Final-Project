#version 460 core

// Struct for Vertex GPU-side
struct Vertex {
	vec4 colour;
	vec2 position;
	vec2 uv;
	uint texHandle;
};

// Buffers
layout (std430, binding = 0) readonly buffer vertexSSBO {
	Vertex vertices[];
};

void main() {
//   vec2 pos[4] = vec2[](
//        vec2(-0.5, -0.5),
//        vec2( 0.5, -0.5),
//        vec2(-0.5,  0.5),
//        vec2( 0.5,  0.5)
//    );
//
//    gl_Position = vec4(pos[gl_VertexID], 0.0, 1.0);

	vec2 pos = vertices[gl_VertexID].position;
	gl_Position = vec4(pos, 0.0, 1.0);
}