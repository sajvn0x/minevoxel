#ifndef TEXT_HPP
#define TEXT_HPP

#include <map>
#include <string>

#include "shader.hpp"

struct Character {
    GLuint texture_id;
    glm::ivec2 size;
    glm::ivec2 bearing;
    GLuint advance;
};

class TextRenderer {
   public:
    TextRenderer() {}
    TextRenderer(const char* font_path, unsigned int font_size);
    void render_text(Shader& shader, std::string const text, float x, float y,
                     float scale, glm::vec3 color);

   private:
    std::map<GLchar, Character> m_characters;
    GLuint VAO, VBO;
};

#endif  // TEXT_HPP
