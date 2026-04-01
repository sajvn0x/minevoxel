#include "app.hpp"

#include <GLFW/glfw3.h>

#include <cstdlib>
#include <iostream>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "shader.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

App::App(const char* app_name, int width, int height)
    : m_width(width),
      m_height(height),
      m_app_name(app_name),
      m_camera(Camera(glm::vec3(0.0f, 0.0f, 3.0f))) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window =
        glfwCreateWindow(m_width, m_height, m_app_name, nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        exit(-1);
    }
    glfwSetWindowUserPointer(m_window, this);

    glfwMakeContextCurrent(m_window);
    glfwSetFramebufferSizeCallback(m_window, App::framebuffer_size_callback);
    glfwSetCursorPosCallback(m_window, App::mouse_callback);
    glfwSetScrollCallback(m_window, App::scroll_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        exit(-1);
    }

    // imgui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 460");
}

App::~App() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
}

float get_height(float x, float z) {
    return std::sin(x * 0.1f) * std::cos(z * 0.1f) * 3.0f;
}

void generate_terrain(int width, int depth, float step,
                      std::vector<TerrainVertex>& vertices,
                      std::vector<unsigned int>& indices) {
    vertices.clear();
    indices.clear();

    for (int z = 0; z < depth; ++z) {
        for (int x = 0; x < width; ++x) {
            float x_pos = x * step;
            float z_pos = z * step;
            float y_pos = get_height(x_pos, z_pos);

            float u = (float)x / (width - 1);
            float v = (float)z / (depth - 1);

            vertices.push_back({glm::vec3(x_pos, y_pos, z_pos), glm::vec2(u, v)});
        }
    }

    for (int z = 0; z < depth - 1; ++z) {
        for (int x = 0; x < width - 1; ++x) {
            unsigned int top_left = z * width + x;
            unsigned int top_right = top_left + 1;
            unsigned int bottom_left = (z + 1) * width + x;
            unsigned int bottom_right = bottom_left + 1;

            indices.push_back(top_left);
            indices.push_back(bottom_left);
            indices.push_back(bottom_right);

            indices.push_back(top_left);
            indices.push_back(bottom_right);
            indices.push_back(top_right);
        }
    }
}

bool App::renderloop_initialize() {
    stbi_set_flip_vertically_on_load(true);

    // shader
    m_shader = Shader("../shaders/cube_vert.glsl", "../shaders/cube_frag.glsl");

    glGenTextures(1, &terrain_texture);
    glBindTexture(GL_TEXTURE_2D, terrain_texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                    GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nr_channels;
    unsigned char* data = stbi_load("../assets/textures/coast_sand_rocks.jpg", &width,
                                    &height, &nr_channels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB,
                     GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cerr << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);

    generate_terrain(256, 256, 0.5, terrain_vertices, terrain_indices);

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER,
                 terrain_vertices.size() * sizeof(TerrainVertex),
                 terrain_vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 terrain_indices.size() * sizeof(unsigned int),
                 terrain_indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex),
                          (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex),
                          (void*)offsetof(TerrainVertex, tex_coord));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    return false;
}

void App::renderloop() {
    while (!glfwWindowShouldClose(m_window)) {
        float current_frame = static_cast<float>(glfwGetTime());
        m_delta_time = current_frame - m_last_frame;
        m_last_frame = current_frame;

        process_input(m_window);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGuiColorEditFlags flags = ImGuiColorEditFlags_NoSmallPreview |
                                    ImGuiColorEditFlags_NoInputs |
                                    ImGuiColorEditFlags_NoAlpha;

        ImGui::Begin("debug");
        ImGui::Checkbox("lines", &IS_LINE);
        ImGui::ColorPicker4("Bg Color", (float*)&m_bg_color, flags);
        ImGui::End();

        glClearColor(m_bg_color.x, m_bg_color.y, m_bg_color.z, m_bg_color.w);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);

        m_shader.use();
        glm::mat4 projection = glm::perspective(
            glm::radians(m_camera.m_zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT,
            0.1f, 100.0f);
        m_shader.set_mat4("projection", projection);
        glm::mat4 view = m_camera.get_view_matrix();
        m_shader.set_mat4("view", view);
        glm::mat4 model = glm::mat4(1.0f);
        m_shader.set_mat4("model", model);

        m_shader.set_vec3("color",
                          glm::vec3(rand() % 256, rand() % 256, rand() % 256));

        if (IS_LINE) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        } else {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }

        m_shader.set_int("terrainTexture", 0);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, terrain_texture);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, terrain_indices.size(), GL_UNSIGNED_INT,
                       0);
        glBindVertexArray(0);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_DEPTH_TEST);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, 0);

        // render imgui
        glEnable(GL_DEPTH_TEST);
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void App::renderloop_exit() {}

void App::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void App::process_input(GLFWwindow* window) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        app->m_camera.process_keyboard(FORWARD, m_delta_time);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        app->m_camera.process_keyboard(BACKWARD, m_delta_time);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        app->m_camera.process_keyboard(LEFT, m_delta_time);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        app->m_camera.process_keyboard(RIGHT, m_delta_time);
}

void App::mouse_callback(GLFWwindow* window, double xpos_in, double ypos_in) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    float xpos = static_cast<float>(xpos_in);
    float ypos = static_cast<float>(ypos_in);

    if (app->m_first_mouse) {
        app->m_last_x = xpos;
        app->m_last_y = ypos;
        app->m_first_mouse = false;
    }

    float xoffset = xpos - app->m_last_x;
    float yoffset = app->m_last_y - ypos;

    app->m_last_x = xpos;
    app->m_last_y = ypos;

    app->m_camera.process_mouse_movement(xoffset, yoffset);
}

void App::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    app->m_camera.process_mouse_scroll(static_cast<float>(yoffset));
}
