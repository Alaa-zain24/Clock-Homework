#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Polygon.cpp" //  √ﬂœ „‰ ÊÃÊœ „·› Polygon.cpp ›Ì ‰›” «·„Ã·œ

using namespace glm;

int width = 800;
int height = 600;

vec3 cameraPos = vec3(0.0f, 0.0f, 4.0f);
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 0.02f;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        cameraPos += cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        cameraPos -= cross(cameraFront, normalize(cross(cameraFront, cameraUp))) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, 1.0f, 0.0f));
        vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
        cameraFront = vec3(rotatedVectorHomogeneous);
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        mat4 rotationMatrix = glm::rotate(mat4(1.0f), 0.001f, vec3(0.0f, -1.0f, 0.0f));
        vec4 rotatedVectorHomogeneous = rotationMatrix * vec4(cameraFront, 1.0f);
        cameraFront = vec3(rotatedVectorHomogeneous);
    }
}

// œ«·… „”«⁄œ… ·≈‰‘«¡ „” ÿÌ· («” Œœ«„ GL_QUADS ·—”„ √”Â·)
std::vector<glm::vec3> createRectangle(float w, float h, float z_pos) {
    std::vector<glm::vec3> v;
    v.push_back(glm::vec3(-w / 2.0f, h / 2.0f, z_pos));
    v.push_back(glm::vec3(w / 2.0f, h / 2.0f, z_pos));
    v.push_back(glm::vec3(w / 2.0f, -h / 2.0f, z_pos));
    v.push_back(glm::vec3(-w / 2.0f, -h / 2.0f, z_pos));
    return v;
}

// œ«·… „”«⁄œ… ·≈‰‘«¡ œ«∆—… («” Œœ«„ GL_TRIANGLE_FAN)
std::vector<glm::vec3> createDisc(float radius, int segments, float z_pos) {
    std::vector<glm::vec3> v;
    v.push_back(glm::vec3(0.0f, 0.0f, z_pos)); // Center
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.14159f * (float)i / (float)segments;
        v.push_back(glm::vec3(
            radius * cos(angle),
            radius * sin(angle),
            z_pos
        ));
    }
    return v;
}

// œ«·… „”«⁄œ… ·≈‰‘«¡ ’‰œÊﬁ À·«ÀÌ «·√»⁄«œ (24 —√”« - ﬂ· ÊÃÂ „” ÿÌ·Ì‰ √Ê 4 —ƒÊ”)
// „·«ÕŸ…: »„« √‰ Polygon   ⁄«„· „⁄ GL_QUADS/GL_TRIANGLE_FAN° ”‰” Œœ„ 6 √ÊÃÂ (24 —√”)
std::vector<glm::vec3> createBox(float w, float h, float d) {
    std::vector<glm::vec3> v;
    float w2 = w / 2.0f, h2 = h / 2.0f, d2 = d / 2.0f;

    // Front face (Z = +d2)
    v.push_back(vec3(-w2, h2, d2)); v.push_back(vec3(w2, h2, d2)); v.push_back(vec3(w2, -h2, d2)); v.push_back(vec3(-w2, -h2, d2));
    // Back face (Z = -d2)
    v.push_back(vec3(-w2, h2, -d2)); v.push_back(vec3(-w2, -h2, -d2)); v.push_back(vec3(w2, -h2, -d2)); v.push_back(vec3(w2, h2, -d2));
    // Top face (Y = +h2)
    v.push_back(vec3(-w2, h2, -d2)); v.push_back(vec3(w2, h2, -d2)); v.push_back(vec3(w2, h2, d2)); v.push_back(vec3(-w2, h2, d2));
    // Bottom face (Y = -h2)
    v.push_back(vec3(-w2, -h2, -d2)); v.push_back(vec3(-w2, -h2, d2)); v.push_back(vec3(w2, -h2, d2)); v.push_back(vec3(w2, -h2, -d2));
    // Left face (X = -w2)
    v.push_back(vec3(-w2, h2, -d2)); v.push_back(vec3(-w2, h2, d2)); v.push_back(vec3(-w2, -h2, d2)); v.push_back(vec3(-w2, -h2, -d2));
    // Right face (X = +w2)
    v.push_back(vec3(w2, h2, d2)); v.push_back(vec3(w2, h2, -d2)); v.push_back(vec3(w2, -h2, -d2)); v.push_back(vec3(w2, -h2, d2));

    return v;
}

int main()
{
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(width, height, "Clock 3D", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);

    Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");

    // ‰ﬁÿ… «·„—ﬂ“ «·„‘ —ﬂ… ·ÊÃÂ «·”«⁄… Ê«·⁄ﬁ«—»
    const vec3 clock_face_center = vec3(0.0f, 0.0f, 0.0f);

    // ⁄„ﬁ «·≈ÿ«— «·ﬂ·Ì
    const float FRAME_DEPTH = 0.2f;
    const float Z_OFFSET_FRAME_FRONT = FRAME_DEPTH / 2.0f; // «·Ê«ÃÂ… «·√„«„Ì… ··≈ÿ«—

    //  — Ì» ÿ»ﬁ«  «·—”„
    const float Z_OFFSET_DIAL = Z_OFFSET_FRAME_FRONT + 0.005f; // «·ﬁ—’ œ«Œ· «·≈ÿ«—
    const float Z_OFFSET_MARKS = Z_OFFSET_DIAL + 0.01f;
    const float Z_OFFSET_HOUR = Z_OFFSET_MARKS + 0.01f;
    const float Z_OFFSET_MINUTE = Z_OFFSET_HOUR + 0.01f;
    const float Z_OFFSET_CENTER_PIN = Z_OFFSET_MINUTE + 0.01f;


    // 1. ≈ÿ«— «·”«⁄… (’‰œÊﬁ 3D) - √”Êœ
    std::vector<vec3> frame_v = createBox(2.0f, 2.0f, FRAME_DEPTH);
    Polygon clock_frame = Polygon(frame_v, vec3(0.0f, 0.0f, 0.0f)); // √”Êœ

    // 2. ÊÃÂ «·”«⁄… «·œ«Œ·Ì (√“—ﬁ œ«ﬂ‰)
    std::vector<vec3> dial_v = createRectangle(1.8f, 1.8f, Z_OFFSET_DIAL);
    Polygon clock_dial = Polygon(dial_v, vec3(0.12f, 0.25f, 0.45f)); // √“—ﬁ œ«ﬂ‰

    // 3. «·„—»⁄ «·„“Œ—› «·œ«Œ·Ì (√“—ﬁ ›« Õ „⁄ ÕœÊœ »Ì÷«¡)
    std::vector<vec3> inner_square_border_v = createRectangle(0.9f, 0.9f, Z_OFFSET_MARKS + 0.005f);
    Polygon inner_square_border = Polygon(inner_square_border_v, vec3(1.0f, 1.0f, 1.0f)); // √»Ì÷ ··ÕœÊœ

    std::vector<vec3> inner_square_v = createRectangle(0.85f, 0.85f, Z_OFFSET_MARKS + 0.01f);
    Polygon inner_square = Polygon(inner_square_v, vec3(0.12f, 0.25f, 0.45f)); // √“—ﬁ œ«ﬂ‰

    // 4. „ƒ‘—«  «·√—ﬁ«„ ( „ÀÌ· «·√—ﬁ«„ »„” ÿÌ·«  ’€Ì—… »Ì÷«¡)
    std::vector<Polygon> hour_markers;
    float marker_radius = 0.8f; // ‰’› ﬁÿ— «·œ«∆—… «· Ì  ÊÃœ ⁄·ÌÂ« «·⁄·«„« 
    for (int i = 0; i < 12; ++i) {
        // «·√»⁄«œ «·¬‰  „À· ⁄—÷ Ê«— ›«⁄ ⁄·«„… «·—ﬁ„ („” ÿÌ·)
        std::vector<vec3> marker_v = createRectangle(0.1f, 0.2f, Z_OFFSET_MARKS);
        Polygon marker = Polygon(marker_v, vec3(1.0f, 1.0f, 1.0f)); // √»Ì÷
        hour_markers.push_back(marker);
    }

    // 5. ⁄ﬁ—» «·”«⁄«  (Hour Hand)
    std::vector<vec3> hour_hand_v = {
        vec3(-0.08f, 0.0f, Z_OFFSET_HOUR), vec3(0.08f, 0.0f, Z_OFFSET_HOUR),
        vec3(0.03f, 0.45f, Z_OFFSET_HOUR), vec3(-0.03f, 0.45f, Z_OFFSET_HOUR) // ‘ﬂ· „œ»»
    };
    Polygon hour_hand = Polygon(hour_hand_v, vec3(0.8f, 0.6f, 0.0f)); // ·Ê‰ –Â»Ì

    // 6. ⁄ﬁ—» «·œﬁ«∆ﬁ (Minute Hand)
    std::vector<vec3> minute_hand_v = {
        vec3(-0.06f, 0.0f, Z_OFFSET_MINUTE), vec3(0.06f, 0.0f, Z_OFFSET_MINUTE),
        vec3(0.02f, 0.7f, Z_OFFSET_MINUTE), vec3(-0.02f, 0.7f, Z_OFFSET_MINUTE) // ‘ﬂ· „œ»»
    };
    Polygon minute_hand = Polygon(minute_hand_v, vec3(0.8f, 0.6f, 0.0f)); // ·Ê‰ –Â»Ì

    // 7. «·œ»Ê” «·„—ﬂ“Ì ··⁄ﬁ«—»
    std::vector<vec3> center_pin_v = createDisc(0.05f, 20, Z_OFFSET_CENTER_PIN);
    Polygon center_pin = Polygon(center_pin_v, vec3(0.8f, 0.6f, 0.0f)); // ·Ê‰ –Â»Ì

    // 8. «·‰Ê«” (Pendulum) - –—«⁄ «·‰Ê«”
    // Ì „ Ê÷⁄ «·‰Ê«” Œ·› «·≈ÿ«— ·ÌŸÂ— √”›·Â
    const float PENDULUM_Z = -FRAME_DEPTH / 2.0f + 0.01f; // √„«„ «·ÊÃÂ «·Œ·›Ì ﬁ·Ì·«
    std::vector<vec3> pendulum_arm_v = createRectangle(0.05f, 1.0f, PENDULUM_Z);
    Polygon pendulum_arm = Polygon(pendulum_arm_v, vec3(0.6f, 0.3f, 0.0f)); // ·Ê‰ Œ‘»Ì/‰Õ«”Ì €«„ﬁ

    // 9. «·‰Ê«” (Pendulum) - Àﬁ· «·‰Ê«” (œ«∆—Ì)
    std::vector<vec3> pendulum_weight_v = createDisc(0.3f, 40, PENDULUM_Z);
    Polygon pendulum_weight = Polygon(pendulum_weight_v, vec3(0.8f, 0.6f, 0.0f)); // ·Ê‰ –Â»Ì

    ourShader.use();

    mat4 projection = mat4(1.0f);
    projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
    ourShader.setMat4("projection", projection);

    // „—ﬂ“ œÊ—«‰ «·‰Ê«” (‰ﬁÿ… «·«— ﬂ«“ √”›· «·≈ÿ«—)
    const vec3 pendulum_pivot = vec3(0.0f, -1.0f, 0.0f);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);
        float time = (float)glfwGetTime();

        glClearColor(0.2f, 0.2f, 0.2f, 1.0f); // Œ·›Ì… —„«œÌ… ›« Õ…
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // «·ﬂ«„Ì—«
        mat4 view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        ourShader.setMat4("view", view);

        // --- —”„ «·”«⁄… ---
        // 1. —”„ ≈ÿ«— «·”«⁄… (3D Box)
        clock_frame.transformation(mat4(1.0f));
        clock_frame.draw(ourShader);

        // 2. —”„ ÊÃÂ «·”«⁄… («·”ÿÕ «·√“—ﬁ)
        // „·«ÕŸ…: «·ﬁ—’ «·√’·Ì ﬂ«‰ 1.8x1.8 ÊÌﬁ⁄ ⁄‰œ Z_OFFSET_DIAL
        clock_dial.transformation(mat4(1.0f));
        clock_dial.draw(ourShader);

        // 3. —”„ «·„—»⁄ «·„“Œ—› «·œ«Œ·Ì
        inner_square_border.transformation(mat4(1.0f));
        inner_square_border.draw(ourShader);
        inner_square.transformation(mat4(1.0f));
        inner_square.draw(ourShader);

        // 4. —”„ „ƒ‘—«  «·√—ﬁ«„
        for (int i = 0; i < 12; ++i) {
            mat4 marker_model = mat4(1.0f);
            // “«ÊÌ… ﬂ· ⁄·«„… («·”«⁄… 12 ⁄‰œ 90 œ—Ã…)
            float angle_degrees = (float)i * 30.0f + 90.0f; // Ì»œ√ „‰ 90 («·”«⁄… 12) À„ 120 («·”«⁄… 1)
            float angle = radians(angle_degrees);

            marker_model = rotate(marker_model, angle, vec3(0.0f, 0.0f, 1.0f));
            //  Õ—Ìﬂ «·⁄·«„… ≈·Ï «·Œ«—Ã
            marker_model = translate(marker_model, vec3(marker_radius, 0.0f, 0.0f));
            //  œÊÌ— «·⁄·«„… „—… √Œ—Ï ·Ã⁄·Â« ⁄„ÊœÌ… ( œÊÌ— 90 œ—Ã… ≈÷«›Ì…)
            marker_model = rotate(marker_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

            //  ⁄œÌ· «·„ƒ‘—«  12 Ê 3 Ê 6 Ê 9 · ﬂÊ‰ √ﬂ»— √Ê „„Ì“… («Œ Ì«—Ì)
            if (i == 0) { // «·”«⁄… 12
                marker_model = scale(marker_model, vec3(1.0f, 1.5f, 1.0f));
            }

            hour_markers[i].transformation(marker_model);
            hour_markers[i].draw(ourShader);
        }

        // 5. «·‰Ê«” («·—ﬁ«’) - «·Õ—ﬂ…
        float pendulum_swing_angle = sin(time * 2.0f) * radians(20.0f);
        mat4 pendulum_model = mat4(1.0f);
        pendulum_model = translate(pendulum_model, pendulum_pivot);
        pendulum_model = rotate(pendulum_model, pendulum_swing_angle, vec3(0.0f, 0.0f, 1.0f));

        // —”„ –—«⁄ «·‰Ê«”
        mat4 arm_transform = translate(pendulum_model, vec3(0.0f, -0.5f, 0.0f));
        pendulum_arm.transformation(arm_transform);
        pendulum_arm.draw(ourShader);

        // —”„ Àﬁ· «·‰Ê«”
        mat4 weight_transform = translate(pendulum_model, vec3(0.0f, -1.0f, 0.0f));
        pendulum_weight.transformation(weight_transform);
        pendulum_weight.draw(ourShader);

        // 6. ⁄ﬁ«—» «·”«⁄… (Hands) - «·Õ—ﬂ…
        // · ﬁ·Ì· ”—⁄… «·œÊ—«‰ »‘ﬂ· ﬂ»Ì— Ãœ« (»ÕÌÀ ·«  ﬂ„· 360 œ—Ã… ›Ì › —… “„‰Ì… ﬁ’Ì—…)
        // ”‰ﬁ”„ ﬁÌ„… 'time' ⁄·Ï „⁄«„· ﬂ»Ì— (1000)
        float slow_time = time / 1000.0f;

        // œÊ—«‰ ⁄ﬁ—» «·œﬁ«∆ﬁ (360 œ—Ã… ›Ì 60 œﬁÌﬁ…)
        float minute_angle = -(slow_time / 60.0f) * 360.0f;
        mat4 minute_hand_model = mat4(1.0f);
        minute_hand_model = rotate(minute_hand_model, radians(minute_angle), vec3(0.0f, 0.0f, 1.0f));
        minute_hand.transformation(minute_hand_model);
        minute_hand.draw(ourShader);

        // œÊ—«‰ ⁄ﬁ—» «·”«⁄«  (360 œ—Ã… ›Ì 12 ”«⁄… = 720 œﬁÌﬁ…)
        float hour_angle = -(slow_time / (60.0f * 12.0f)) * 360.0f;
        mat4 hour_hand_model = mat4(1.0f);
        hour_hand_model = rotate(hour_hand_model, radians(hour_angle), vec3(0.0f, 0.0f, 1.0f));
        hour_hand.transformation(hour_hand_model);
        hour_hand.draw(ourShader);

        // —”„ «·œ»Ê” «·„—ﬂ“Ì ›Êﬁ «·⁄ﬁ«—»
        center_pin.transformation(mat4(1.0f));
        center_pin.draw(ourShader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Õ–› «·‹ VAOs Ê«·‹ VBOs
    clock_frame.deleteBuffers();
    clock_dial.deleteBuffers();
    inner_square_border.deleteBuffers();
    inner_square.deleteBuffers();
    for (auto& marker : hour_markers) {
        marker.deleteBuffers();
    }
    hour_hand.deleteBuffers();
    minute_hand.deleteBuffers();
    center_pin.deleteBuffers();
    pendulum_arm.deleteBuffers();
    pendulum_weight.deleteBuffers();

    glfwTerminate();
    return 0;
}