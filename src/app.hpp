#ifndef APP_HPP
#define APP_HPP

// clang-format off
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
// clang-format on

#include "camera.hpp"
#include "cube.hpp"
#include "imgui/imgui.h"
#include "model.hpp"
#include "shader.hpp"
#include "text.hpp"

struct TerrainVertex {
    glm::vec3 position;
    glm::vec2 tex_coord;
};

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

class App {
   public:
    App(const char* app_name, int width, int height);
    ~App();

    bool renderloop_initialize();
    void renderloop();
    void renderloop_exit();

   private:
    static void framebuffer_size_callback(GLFWwindow* window, int width,
                                          int height);
    void process_input(GLFWwindow* window);
    static void mouse_callback(GLFWwindow* window, double xpos_in,
                               double ypos_in);
    static void scroll_callback(GLFWwindow* window, double xoffset,
                                double yoffset);

    GLFWwindow* m_window;
    int m_width, m_height;
    const char* m_app_name;
    Camera m_camera;
    Shader m_shader;
    Shader m_text_shader;
    Model m_model;
    Cube m_cube;
    TextRenderer m_text_renderer;
    unsigned int VAO, VBO, EBO;
    unsigned int m_texture;
    float m_delta_time = 0.0f;
    float m_last_frame = 0.0f;
    float m_last_x = SCR_WIDTH / 2.0f;
    float m_last_y = SCR_HEIGHT / 2.0f;
    bool m_first_mouse = true;

    ImVec4 m_bg_color = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);

    bool IS_LINE = false;
    bool IS_CUBE = false;

    // terrain
    std::vector<TerrainVertex> terrain_vertices;
    std::vector<unsigned int> terrain_indices;
    unsigned int terrain_texture;
};

#endif  //  APP_HPP
