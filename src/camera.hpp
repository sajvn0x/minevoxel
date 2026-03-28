#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum CameraMovement { FORWARD, BACKWARD, LEFT, RIGHT };

const float YAW = -90.0f;
const float PITCH = 0.0f;
const float SPEED = 2.5f;
const float SENSITIVITY = 0.1f;
const float ZOOM = 45.0f;

class Camera {
   public:
    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldup;
    // euler angles
    float m_yaw;
    float m_pitch;
    // camera options
    float m_movement_speed;
    float m_mouse_sensitivity;
    float m_zoom;

    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW,
           float pitch = PITCH);

    Camera(float pos_x, float pos_y, float pos_z, float up_x, float up_y,
           float up_z, float yaw, float pitch);

    glm::mat4 get_view_matrix();
    void process_keyboard(CameraMovement direction, float delta_time);
    void process_mouse_movement(float xoffset, float yoffset,
                                GLboolean contrain_pitch = true);
    void process_mouse_scroll(float yoffset);

   private:
    void update_camera_vectors();
};

#endif  // CAMERA_H
