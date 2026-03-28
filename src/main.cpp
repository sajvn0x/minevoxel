#include "app.hpp"

const char* APP_NAME = "minevoxel";
const int WIDTH = 800;
const int HEIGHT = 600;

int main(void) {
    App app(APP_NAME, WIDTH, HEIGHT);

    app.renderloop_initialize();
    app.renderloop();
    app.renderloop_exit();

    return 0;
}
