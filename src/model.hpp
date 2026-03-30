#ifndef MODEL_HPP
#define MODEL_HPP

#include <assimp/scene.h>

#include <string>
#include <vector>

#include "mesh.hpp"
#include "shader.hpp"

class Model {
   public:
    std::vector<Texture> m_textures_loaded;
    std::vector<Mesh> m_meshes;
    std::string m_directory;
    bool gamma_correction;

    Model() {}
    Model(std::string const &path, bool gamma = false);
    void draw(Shader &shader);

   private:
    void load_model(std::string const &path);
    void process_node(aiNode *node, const aiScene *scene);
    Mesh process_mesh(aiMesh *mesh, const aiScene *scene);
    std::vector<Texture> load_material_textures(aiMaterial *mat,
                                                aiTextureType type,
                                                std::string type_name);
};

#endif  // MODEL_HPP
