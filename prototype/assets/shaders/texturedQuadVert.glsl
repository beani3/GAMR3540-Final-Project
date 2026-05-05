#version 460 core

//extension GL_ARB_bindless_texture : require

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

out vec2 aUV;
out vec4 aCol;

//flat out int fsInstance; // Needed to select which texture 

void main() {
	vec2 pos = vertices[gl_InstanceID].position;
	gl_Position = vec4(pos, 1.0, 1.0);

	aUV = vertices[gl_InstanceID].uv;
	aCol = vertices[gl_InstanceID].colour;
	//fsInstance = gl_InstanceID;
}