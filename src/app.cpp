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

bool App::renderloop_initialize() {
    stbi_set_flip_vertically_on_load(true);

    // model
    m_model = Model("../assets/backpack/backpack.obj");

    // shader
    m_shader = Shader("../shaders/shader.vert", "../shaders/shader.frag");
    m_text_shader =
        Shader("../shaders/text_vert.glsl", "../shaders/text_frag.glsl");

    // text
    m_text_renderer = TextRenderer("../assets/fonts/slider/SLIDER.ttf", 48);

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
        m_model.draw(m_shader);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_DEPTH_TEST);

        m_text_shader.use();
        glm::mat4 text_projection =
            glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT);
        m_text_shader.set_mat4("projection", text_projection);
        m_text_renderer.render_text(m_text_shader, "Hello World", 25.0f, 25.0f,
                                    1.0f, glm::vec3(0.5f, 0.8f, 0.2f));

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
