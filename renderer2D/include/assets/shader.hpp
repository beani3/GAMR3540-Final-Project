/**
 * @file shader.hpp
 * @brief Declarations for Shader and ShaderDescription used in OpenGL rendering.
 */
#pragma once
#include <renderer2D.hpp>
#include <glm/glm.hpp>
#include <string>

 /**
  * @brief Describes shader source code used to build a Shader.
  *
  * This structure stores references to vertex and fragment
  * shader source strings. The referenced strings must outlive
  * this structure.
  */
struct ShaderDescription {
	/** Vertex shader GLSL source code */
	const std::string& vertexSrc{};
	/** Fragment shader GLSL source code */
	const std::string& fragmentSrc{};

	/**
	 * @brief Default constructor.
	 *
	 * Creates an empty ShaderDescription.
	 */
	ShaderDescription() = default;

	/**
	 * @brief Constructs a ShaderDescription from source strings.
	 *
	 * @param vtxSrc Vertex shader source code.
	 * @param frSrc  Fragment shader source code.
	 */
	ShaderDescription(const std::string& vtxSrc, const std::string& frSrc) :
		vertexSrc(vtxSrc),
		fragmentSrc(frSrc)
	{}
};

/**
 * @brief Manages creation and compilation of OpenGL shaders.
 */
class Shader {
public:
	Shader() = default; //!< Default Ctor
	/**
	 * @brief Constructs a Shader and compiles provided shader sources.
	 *
	 * @param shaderObj   OpenGL shader object handle.
	 * @param desc        ShaderDescription containing shader source code.
	 * @param shaderType  Shader type (e.g. GL_VERTEX_SHADER or GL_FRAGMENT_SHADER).
	 */
	Shader(GLuint shaderObj, const ShaderDescription& desc, GLuint shaderType);
	/**
	* @brief Compiles an OpenGL shader from source code.
	*
	* @param shaderObj   OpenGL shader object handle.
	* @param src         GLSL source code.
	* @param shaderType  Shader type to compile.
	*
	* @return true if compilation succeeds.
	*/
	bool CompileShader(GLuint shaderObj, const std::string& src, GLuint shaderType);
};