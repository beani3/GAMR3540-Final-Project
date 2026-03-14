#pragma once
#include <renderer2D.hpp>
#include <glm/glm.hpp>
#include <string>

struct ShaderDescription {
	const std::string& vertexSrc{};
	const std::string& fragmentSrc{};

	ShaderDescription() = default;

	ShaderDescription(const std::string& vtxSrc, const std::string& frSrc) :
		vertexSrc(vtxSrc),
		fragmentSrc(frSrc)
	{}
};

class Shader {
public:
	Shader() = default;
	Shader(GLuint shaderObj, const ShaderDescription& desc, GLuint shaderType);
	bool CompileShader(GLuint shaderObj, const std::string& src, GLuint shaderType);
};