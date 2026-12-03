#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

// Shader program jako objekt (RAII):
// konstruktor ho přeloží, destruktor uvolní
class ShaderProgram {
public:
  ShaderProgram(const std::string &vertex_path,
                const std::string &fragment_path);
  ~ShaderProgram();

  // zákaz kopírování
  ShaderProgram(const ShaderProgram &) = delete;
  ShaderProgram &operator=(const ShaderProgram &) = delete;

  void use() const; // další kreslení použije tento program
  void set_mat4(const std::string &name, const glm::mat4 &value) const;

  void set_vec3(const std::string &name, const glm::vec3 &value) const;

private:
  // Umístění uniformu se hledá jen poprvé, pak se bere z mezipaměti.
  GLint uniform_location(const std::string &name) const;

  GLuint id = 0;
  mutable std::unordered_map<std::string, GLint> uniform_locations;
};
