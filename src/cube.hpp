#ifndef CUBE_HPP
#define CUBE_HPP

#include "shader.hpp"

struct VertexCube {
    float x, y, z;
    float r, g, b;
};

class Cube {
   public:
    Cube() {}
    void load();
    void draw(Shader& shader);

   private:
    unsigned int VAO, VBO, EBO;
};

#endif  //  CUBE_HPP
