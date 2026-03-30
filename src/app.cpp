#include "app.hpp"

#include <GLFW/glfw3.h>

#include <cstdlib>
#include <iostream>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "shader.hpp"

static float vertices[] = {
    // Front face (z = +0.5)
    -0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f,  // red
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
    // Back face (z = -0.5)
    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,  // green
    0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
    // Left face (x = -0.5)
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // blue
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
    // Right face (x = +0.5)
    0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f,  // yellow
    0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 1.0f, 0.0f,
    // Top face (y = +0.5)
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 1.0f,  // cyan
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 1.0f,
    // Bottom face (y = -0.5)
    -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 1.0f,  // magenta
    -0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 1.0f, 0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 1.0f};

// Indices for each face (two triangles)
unsigned int indices[] = {
    0,  1,  2,  2,  3,  0,   // front
    4,  5,  6,  6,  7,  4,   // back
    8,  9,  10, 10, 11, 8,   // left
    12, 13, 14, 14, 15, 12,  // right
    16, 17, 18, 18, 19, 16,  // top
    20, 21, 22, 22, 23, 20   // bottom
};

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

bool App::renderloop_initialize() {
    glEnable(GL_DEPTH_TEST);

    // shader
    m_shader = Shader("../shaders/shader.vert", "../shaders/shader.frag");

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                          (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                          (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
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

        ImGui::Begin("window");
        ImGui::Text("hello gui");
        ImGui::End();

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_shader.use();
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        glm::mat4 projection = glm::perspective(
            glm::radians(m_camera.m_zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT,
            0.1f, 100.0f);
        m_shader.set_mat4("projection", projection);
        // camera/view transformation
        glm::mat4 view = m_camera.get_view_matrix();
        m_shader.set_mat4("view", view);

        glm::mat4 model = glm::mat4(1.0f);
        m_shader.set_mat4("model", model);

        // render imgui
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void App::renderloop_exit() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(m_shader.ID);
}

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
