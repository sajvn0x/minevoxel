#ifndef APP_HPP
#define APP_HPP

// clang-format off
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// clang-format on

class App {
   public:
    const char* m_app_name;
    int m_width, m_height;

    App(const char* app_name, int width, int height);
    ~App();
    bool renderloop_initialize();
    void renderloop();
    void renderloop_exit();

    static void framebuffer_size_callback(GLFWwindow* window, int width,
                                          int height);

   private:
    GLFWwindow* m_window;
};

#endif  //  APP_HPP
