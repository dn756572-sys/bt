#include <iostream>
#include <vector>
#include <cmath>
#include <map>
#include <string>
#include <algorithm>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// ==================== CẤU HÌNH CHUNG ====================
const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1080;

// ==================== CAMERA ====================
glm::vec3 cameraPos = glm::vec3(0.0f, 2.5f, 12.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float cameraSpeed = 5.0f;
float yaw = -90.0f;
float pitch = -10.0f;
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// ==================== THỜI GIAN ====================
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// ==================== TRẠNG THÁI HỆ THỐNG ====================
bool lightsOn[9] = { true, true, true, true, true, true, true, true, true };
bool fansOn[6] = { false, false, false, false, false, false };
bool airconOn[3] = { false, false, false };
bool projectorOn = true;
bool screenIsLowering = false;
bool screenIsRaising = false;   // Thêm biến mới
bool windowsNeedUpdate = false;
float fanRotation[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
float lightIntensity = 1.0f;
float curtainPosition[3] = { 1.0f, 1.0f, 1.0f }; // 1.0 = mở hoàn toàn, 0.0 = đóng
float projectorScreenHeight = 0.0f;
float projectorRotation = 0.0f;
float projectorAngle = 30.0f;
float doorAngle[2] = { 0.0f, 0.0f }; // Hai cánh cửa
//float windowSlidePosition[3] = { 0.0f, 0.0f, 0.0f }; // 3 cửa sổ trượt ngang
float airconLouverAngle[3] = { 0.0f, 0.0f, 0.0f };
float teacherChairRotation = 0.0f;
float drawerOpenness = 0.0f; // Ngăn kéo bàn giáo viên
float cabinetDoorAngle[2] = { 0.0f, 0.0f }; // Hai cửa tủ bàn giáo viên
float curtainHeight[3] = { 1.0f, 1.0f, 1.0f };
//bool windowOpen[3] = { false, false, false };
bool curtainsNeedUpdate = false;
float screenTargetHeight = 0.0f;
float windowSlideTarget[3] = { 0.0f, 0.0f, 0.0f }; // Mục tiêu trượt (0.0f = đóng, 1.0f = mở)
float windowSlideCurrent[3] = { 0.0f, 0.0f, 0.0f }; // Vị trí hiện tại
bool windowMoving[3] = { false, false, false }; // Đang di chuyển
float panelDoorAngle = 0.0f;  // Góc mở cửa tủ điện (0 = đóng, 90 = mở hoàn toàn)
bool panelDoorOpen = false;   // Trạng thái cửa tủ điện
const float PANEL_DEPTH = 0.15f;    // Chiều sâu (gắn vào tường)
const float PANEL_HEIGHT = 0.6f;    // Chiều cao
const float PANEL_WIDTH = 0.5f;     // Chiều rộng (song song với tường)

bool doorOpen[2] = { false, false }; // Trạng thái mở/đóng cửa
// ==================== KÍCH THƯỚC PHÒNG ====================
const float ROOM_WIDTH = 16.0f;  // Tăng từ 15.0f
const float ROOM_LENGTH = 24.0f; // Tăng từ 20.0f
const float ROOM_HEIGHT = 4.5f;  // Tăng từ 4.0f

// ==================== HÀM TIỆN ÍCH ====================
template<typename T>
T clamp(T value, T min, T max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

// ==================== CALLBACK HÀM ====================
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = static_cast<float>(xpos);
        lastY = static_cast<float>(ypos);
        firstMouse = false;
    }

    float xoffset = static_cast<float>(xpos) - lastX;
    float yoffset = lastY - static_cast<float>(ypos);
    lastX = static_cast<float>(xpos);
    lastY = static_cast<float>(ypos);

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = cameraSpeed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        cameraPos += speed * cameraUp;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        cameraPos -= speed * cameraUp;

    // Điều khiển cửa tủ điện - Phím F2 (mở), F3 (đóng)
    if (glfwGetKey(window, GLFW_KEY_F9) == GLFW_PRESS) {
        panelDoorAngle = glm::min(panelDoorAngle + 2.0f, 90.0f);
        panelDoorOpen = panelDoorAngle > 0.0f;
        glfwWaitEventsTimeout(0.05f);
    }
    if (glfwGetKey(window, GLFW_KEY_F10) == GLFW_PRESS) {
        panelDoorAngle = glm::max(panelDoorAngle - 2.0f, 0.0f);
        panelDoorOpen = panelDoorAngle > 0.0f;
        glfwWaitEventsTimeout(0.05f);
    }

    // Điều khiển đèn (theo nhóm 3)
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
        for (int i = 0; i < 3; i++) lightsOn[i] = !lightsOn[i];
        glfwWaitEventsTimeout(0.2f);
    }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        for (int i = 3; i < 6; i++) lightsOn[i] = !lightsOn[i];
        glfwWaitEventsTimeout(0.2f);
    }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
        for (int i = 6; i < 9; i++) lightsOn[i] = !lightsOn[i];
        glfwWaitEventsTimeout(0.2f);
    }

    // Điều khiển quạt (6 quạt)
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) {
        for (int i = 0; i < 6; i++) fansOn[i] = !fansOn[i];
        glfwWaitEventsTimeout(0.2f);
    }

    // Điều khiển điều hòa (3 máy)
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) {
        for (int i = 0; i < 3; i++) airconOn[i] = !airconOn[i];
        glfwWaitEventsTimeout(0.2f);
    }

    // Điều khiển rèm cửa (3 rèm)
    static bool keyU_pressed = false, keyI_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS && !keyU_pressed) {
        curtainPosition[0] = clamp(curtainPosition[0] + 0.1f, 0.0f, 1.0f);
        curtainsNeedUpdate = true;
        keyU_pressed = true;
        std::cout << "Rèm 1: " << curtainPosition[0] * 100 << "% mở" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_RELEASE) {
        keyU_pressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS && !keyI_pressed) {
        curtainPosition[0] = clamp(curtainPosition[0] - 0.1f, 0.0f, 1.0f);
        curtainsNeedUpdate = true;
        keyI_pressed = true;
        std::cout << "Rèm 1: " << curtainPosition[0] * 100 << "% mở" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_RELEASE) {
        keyI_pressed = false;
    }

    // Rèm 2 - Phím 0 (kéo lên), B (thả xuống)
    static bool keyO_pressed = false, keyP_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS && !keyO_pressed) {
        curtainPosition[1] = clamp(curtainPosition[1] + 0.1f, 0.0f, 1.0f);
        curtainsNeedUpdate = true;
        keyO_pressed = true;
        std::cout << "Rèm 2: " << curtainPosition[1] * 100 << "% mở" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_RELEASE) {
        keyO_pressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS && !keyP_pressed) {
        curtainPosition[1] = clamp(curtainPosition[1] - 0.1f, 0.0f, 1.0f);
        curtainsNeedUpdate = true;
        keyP_pressed = true;
        std::cout << "Rèm 2: " << curtainPosition[1] * 100 << "% mở" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE) {
        keyP_pressed = false;
    }

    // Rèm 3 - Phím N (kéo lên), M (thả xuống)
    static bool keyJ_pressed = false, keyK_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS && !keyJ_pressed) {
        curtainPosition[2] = clamp(curtainPosition[2] + 0.1f, 0.0f, 1.0f);
        curtainsNeedUpdate = true;
        keyJ_pressed = true;
        std::cout << "Rèm 3: " << curtainPosition[2] * 100 << "% mở" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_RELEASE) {
        keyJ_pressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS && !keyK_pressed) {
        curtainPosition[2] = clamp(curtainPosition[2] - 0.1f, 0.0f, 1.0f);
        curtainsNeedUpdate = true;
        keyK_pressed = true;
        std::cout << "Rèm 3: " << curtainPosition[2] * 100 << "% mở" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_RELEASE) {
        keyK_pressed = false;
    }

    // Reset tất cả rèm - Phím R
    static bool keyR_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS && !keyR_pressed) {
        curtainPosition[0] = 1.0f;
        curtainPosition[1] = 1.0f;
        curtainPosition[2] = 1.0f;
        curtainsNeedUpdate = true;
        keyR_pressed = true;
        std::cout << "Đã mở tất cả rèm" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_RELEASE) {
        keyR_pressed = false;
    }

    // Đóng tất cả rèm - Phím T
    static bool keyT_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS && !keyT_pressed) {
        curtainPosition[0] = 0.0f;
        curtainPosition[1] = 0.0f;
        curtainPosition[2] = 0.0f;
        curtainsNeedUpdate = true;
        keyT_pressed = true;
        std::cout << "Đã đóng tất cả rèm" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_RELEASE) {
        keyT_pressed = false;
    }


    // Điều khiển màn chiếu
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) {
        screenIsLowering = true;
        screenIsRaising = false;
        glfwWaitEventsTimeout(0.2f);
    }
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS) {
        screenIsRaising = true;
        screenIsLowering = false;
        glfwWaitEventsTimeout(0.2f);
    }

    // Điều khiển cửa ra vào (2 cửa)
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        doorAngle[0] = clamp(doorAngle[0] + 2.0f, 0.0f, 90.0f);
        glfwWaitEventsTimeout(0.05f);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        doorAngle[0] = clamp(doorAngle[0] - 2.0f, 0.0f, 90.0f);
        glfwWaitEventsTimeout(0.05f);
    }
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS) {
        doorAngle[1] = clamp(doorAngle[1] + 2.0f, 0.0f, 90.0f);
        glfwWaitEventsTimeout(0.05f);
    }
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS) {
        doorAngle[1] = clamp(doorAngle[1] - 2.0f, 0.0f, 90.0f);
        glfwWaitEventsTimeout(0.05f);
    }

    // Điều khiển cửa sổ trượt ngang (3 cửa)
    // Cửa sổ 1 - Cánh giữa trượt
    static bool keyF1_pressed = false, keyF2_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_F1) == GLFW_PRESS && !keyF1_pressed) {
        windowSlideTarget[0] = (windowSlideTarget[0] > 0.5f) ? 0.0f : 1.0f; // Chuyển đổi
        windowMoving[0] = true;
        keyF1_pressed = true;
        std::cout << "Cửa sổ 1: " << (windowSlideTarget[0] > 0.5f ? "Mở" : "Đóng") << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_F1) == GLFW_RELEASE) keyF1_pressed = false;

    // Cửa sổ 2 - Cánh giữa trượt
    static bool keyF3_pressed = false, keyF4_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS && !keyF3_pressed) {
        windowSlideTarget[1] = (windowSlideTarget[1] > 0.5f) ? 0.0f : 1.0f;
        windowMoving[1] = true;
        keyF3_pressed = true;
        std::cout << "Cửa sổ 2: " << (windowSlideTarget[1] > 0.5f ? "Mở" : "Đóng") << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_F3) == GLFW_RELEASE) keyF3_pressed = false;

    // Cửa sổ 3 - Cánh giữa trượt
    static bool keyF5_pressed = false, keyF6_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_F5) == GLFW_PRESS && !keyF5_pressed) {
        windowSlideTarget[2] = (windowSlideTarget[2] > 0.5f) ? 0.0f : 1.0f;
        windowMoving[2] = true;
        keyF5_pressed = true;
        std::cout << "Cửa sổ 3: " << (windowSlideTarget[2] > 0.5f ? "Mở" : "Đóng") << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_F5) == GLFW_RELEASE) keyF5_pressed = false;

    // Đóng/mở tất cả cửa sổ
    static bool keyF7_pressed = false, keyF8_pressed = false;
    if (glfwGetKey(window, GLFW_KEY_F7) == GLFW_PRESS && !keyF7_pressed) {
        for (int i = 0; i < 3; i++) {
            windowSlideTarget[i] = 1.0f; // Mở tất cả
            windowMoving[i] = true;
        }
        keyF7_pressed = true;
        std::cout << "Mở tất cả cửa sổ" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_F7) == GLFW_RELEASE) keyF7_pressed = false;

    if (glfwGetKey(window, GLFW_KEY_F8) == GLFW_PRESS && !keyF8_pressed) {
        for (int i = 0; i < 3; i++) {
            windowSlideTarget[i] = 0.0f; // Đóng tất cả
            windowMoving[i] = true;
        }
        keyF8_pressed = true;
        std::cout << "Đóng tất cả cửa sổ" << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_F8) == GLFW_RELEASE) keyF8_pressed = false;


    // Điều chỉnh độ sáng
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        lightIntensity = clamp(lightIntensity + 0.1f, 0.1f, 2.0f);
        glfwWaitEventsTimeout(0.1f);
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        lightIntensity = clamp(lightIntensity - 0.1f, 0.1f, 2.0f);
        glfwWaitEventsTimeout(0.1f);
    }

    // Xoay ghế giáo viên
  /*  if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) {
        teacherChairRotation += 5.0f;
        if (teacherChairRotation > 360.0f) teacherChairRotation -= 360.0f;
        glfwWaitEventsTimeout(0.1f);
    }
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) {
        teacherChairRotation -= 5.0f;
        if (teacherChairRotation < 0.0f) teacherChairRotation += 360.0f;
        glfwWaitEventsTimeout(0.1f);
    }

    // Ngăn kéo bàn giáo viên
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) {
        drawerOpenness = clamp(drawerOpenness + 0.1f, 0.0f, 1.0f);
        glfwWaitEventsTimeout(0.1f);
    }
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
        drawerOpenness = clamp(drawerOpenness - 0.1f, 0.0f, 1.0f);
        glfwWaitEventsTimeout(0.1f);
    }
*/
// Cửa tủ bàn giáo viên
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        cabinetDoorAngle[0] = clamp(cabinetDoorAngle[0] + 2.0f, 0.0f, 90.0f);
        cabinetDoorAngle[1] = clamp(cabinetDoorAngle[1] + 2.0f, 0.0f, 90.0f);
        glfwWaitEventsTimeout(0.1f);
    }
    if (glfwGetKey(window, GLFW_KEY_COMMA) == GLFW_PRESS) {
        cabinetDoorAngle[0] = clamp(cabinetDoorAngle[0] - 2.0f, 0.0f, 90.0f);
        cabinetDoorAngle[1] = clamp(cabinetDoorAngle[1] - 2.0f, 0.0f, 90.0f);
        glfwWaitEventsTimeout(0.1f);
    }

    // Xoay máy chiếu
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
        projectorAngle = clamp(projectorAngle + 2.0f, 0.0f, 60.0f);
        glfwWaitEventsTimeout(0.1f);
    }
    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) {
        projectorAngle = clamp(projectorAngle - 2.0f, 0.0f, 60.0f);
        glfwWaitEventsTimeout(0.1f);
    }

}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

// ==================== SHADER PBR ====================
const char* vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;
    layout (location = 2) in vec2 aTexCoords;
    
    out vec3 FragPos;
    out vec3 Normal;
    out vec2 TexCoords;
    out vec4 FragPosLightSpace;
    
    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    uniform mat4 lightSpaceMatrix;
    
    void main()
    {
        FragPos = vec3(model * vec4(aPos, 1.0));
        Normal = mat3(transpose(inverse(model))) * aNormal;
        TexCoords = aTexCoords;
        FragPosLightSpace = lightSpaceMatrix * vec4(FragPos, 1.0);
        gl_Position = projection * view * vec4(FragPos, 1.0);
    }
)";

const char* fragmentShaderSource = R"(
    #version 330 core
    out vec4 FragColor;
    
    in vec3 FragPos;
    in vec3 Normal;
    in vec2 TexCoords;
    in vec4 FragPosLightSpace;
    
    uniform vec3 albedo;
    uniform float metallic;
    uniform float roughness;
    uniform float ao;
    uniform vec3 emissive;
    uniform float emissiveStrength;
    
    uniform vec3 lightPositions[16];
    uniform vec3 lightColors[16];
    uniform int lightCount;
    uniform float ambientStrength;
    
    uniform vec3 viewPos;
    uniform sampler2D shadowMap;
    
    const float PI = 3.14159265359;
    
    float DistributionGGX(vec3 N, vec3 H, float roughness)
    {
        float a = roughness * roughness;
        float a2 = a * a;
        float NdotH = max(dot(N, H), 0.0);
        float NdotH2 = NdotH * NdotH;
        
        float denom = (NdotH2 * (a2 - 1.0) + 1.0);
        denom = PI * denom * denom;
        
        return a2 / max(denom, 0.0000001);
    }
    
    float GeometrySchlickGGX(float NdotV, float roughness)
    {
        float r = (roughness + 1.0);
        float k = (r * r) / 8.0;
        
        return NdotV / (NdotV * (1.0 - k) + k);
    }
    
    float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
    {
        float NdotV = max(dot(N, V), 0.0);
        float NdotL = max(dot(N, L), 0.0);
        float ggx2 = GeometrySchlickGGX(NdotV, roughness);
        float ggx1 = GeometrySchlickGGX(NdotL, roughness);
        
        return ggx1 * ggx2;
    }
    
    vec3 fresnelSchlick(float cosTheta, vec3 F0)
    {
        return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
    }
    
    float ShadowCalculation(vec4 fragPosLightSpace)
    {
        vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
        projCoords = projCoords * 0.5 + 0.5;
        
        if(projCoords.z > 1.0)
            return 0.0;
            
        float closestDepth = texture(shadowMap, projCoords.xy).r;
        float currentDepth = projCoords.z;
        
        float bias = 0.001;
        float shadow = 0.0;
        vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
        for(int x = -1; x <= 1; ++x)
        {
            for(int y = -1; y <= 1; ++y)
            {
                float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
                shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
            }
        }
        shadow /= 9.0;
        
        float dist = length(viewPos - FragPos);
        shadow *= clamp(1.0 - dist / 25.0, 0.0, 1.0);
        
        return shadow;
    }
    
    void main()
    {
        vec3 N = normalize(Normal);
        vec3 V = normalize(viewPos - FragPos);
        
        vec3 F0 = vec3(0.04);
        F0 = mix(F0, albedo, metallic);
        
        vec3 Lo = vec3(0.0);
        
        for(int i = 0; i < lightCount; ++i)
        {
            vec3 L = normalize(lightPositions[i] - FragPos);
            vec3 H = normalize(V + L);
            float distance = length(lightPositions[i] - FragPos);
            float attenuation = 1.0 / (distance * distance);
            vec3 radiance = lightColors[i] * attenuation * ambientStrength;
            
            float NDF = DistributionGGX(N, H, roughness);
            float G = GeometrySmith(N, V, L, roughness);
            vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);
            
            vec3 numerator = NDF * G * F;
            float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
            vec3 specular = numerator / denominator;
            
            vec3 kS = F;
            vec3 kD = vec3(1.0) - kS;
            kD *= 1.0 - metallic;
            
            float NdotL = max(dot(N, L), 0.0);
            Lo += (kD * albedo / PI + specular) * radiance * NdotL;
        }
        
        float shadow = ShadowCalculation(FragPosLightSpace);
        vec3 ambient = vec3(0.15 * ambientStrength) * albedo * ao;
        
        vec3 lighting = ambient + (1.0 - shadow * 0.5) * Lo;
        lighting += emissive * emissiveStrength;
        lighting = max(lighting, vec3(0.1));
        
        vec3 color = pow(lighting, vec3(1.0/2.2));
        
        FragColor = vec4(color, 1.0);
    }
)";

const char* depthVertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    
    uniform mat4 lightSpaceMatrix;
    uniform mat4 model;
    
    void main()
    {
        gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
    }
)";

const char* depthFragmentShaderSource = R"(
    #version 330 core
    void main() { }
)";

// ==================== TIỆN ÍCH ====================
unsigned int compileShader(const char* vertexSource, const char* fragmentSource) {
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, NULL);
    glCompileShader(vertexShader);

    // Kiểm tra lỗi vertex shader
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
    glCompileShader(fragmentShader);

    // Kiểm tra lỗi fragment shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Kiểm tra lỗi linking
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

unsigned int createCubeVAO() {
    float vertices[] = {
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return VAO;
}

unsigned int createPlaneVAO() {
    float vertices[] = {
        -0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f,
         0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
         0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,
         0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,
        -0.5f, 0.0f,  0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f,
        -0.5f, 0.0f, -0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return VAO;
}



// ==================== CẤU TRÚC VẬT LIỆU ====================
struct Material {
    glm::vec3 albedo;
    float metallic;
    float roughness;
    float ao;
    glm::vec3 emissive;
    float emissiveStrength;

    Material(glm::vec3 alb = glm::vec3(0.7f, 0.7f, 0.7f),
        float met = 0.2f,
        float rough = 0.5f,
        float ao_val = 1.0f,
        glm::vec3 emis = glm::vec3(0.0f),
        float emisStr = 0.0f)
        : albedo(alb), metallic(met), roughness(rough),
        ao(ao_val), emissive(emis), emissiveStrength(emisStr) {}
};

// ==================== LỚP ĐỐI TƯỢNG ====================
class GameObject {
public:
    glm::mat4 model;
    Material material;
    std::string name;
    glm::vec3 position;
    glm::vec3 scale;
    glm::vec3 rotation;
    bool isActive;

    GameObject(std::string n, glm::vec3 pos, glm::vec3 scl, glm::vec3 rot = glm::vec3(0.0f))
        : name(n), position(pos), scale(scl), rotation(rot), isActive(true) {
        updateModelMatrix();

        material = Material();
    }

    void updateModelMatrix() {
        model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, scale);
    }

    void setMaterial(Material mat) {
        material = mat;
    }

    void setPosition(glm::vec3 pos) {
        position = pos;
        updateModelMatrix();
    }

    void setRotation(glm::vec3 rot) {
        rotation = rot;
        updateModelMatrix();
    }

    void rotate(float angle, glm::vec3 axis) {
        if (axis.x > 0) rotation.x += angle;
        if (axis.y > 0) rotation.y += angle;
        if (axis.z > 0) rotation.z += angle;
        updateModelMatrix();
    }
};

// ==================== HÀM VẼ ====================
void drawCube(unsigned int shader, unsigned int VAO, GameObject& obj) {
    if (!obj.isActive) return;

    GLint modelLoc = glGetUniformLocation(shader, "model");
    if (modelLoc != -1) {
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(obj.model));
    }

    GLint albedoLoc = glGetUniformLocation(shader, "albedo");
    if (albedoLoc != -1) {
        glUniform3fv(albedoLoc, 1, glm::value_ptr(obj.material.albedo));
    }

    GLint metallicLoc = glGetUniformLocation(shader, "metallic");
    if (metallicLoc != -1) {
        glUniform1f(metallicLoc, obj.material.metallic);
    }

    GLint roughnessLoc = glGetUniformLocation(shader, "roughness");
    if (roughnessLoc != -1) {
        glUniform1f(roughnessLoc, obj.material.roughness);
    }

    GLint aoLoc = glGetUniformLocation(shader, "ao");
    if (aoLoc != -1) {
        glUniform1f(aoLoc, obj.material.ao);
    }

    GLint emissiveLoc = glGetUniformLocation(shader, "emissive");
    if (emissiveLoc != -1) {
        glUniform3fv(emissiveLoc, 1, glm::value_ptr(obj.material.emissive));
    }

    GLint emissiveStrengthLoc = glGetUniformLocation(shader, "emissiveStrength");
    if (emissiveStrengthLoc != -1) {
        glUniform1f(emissiveStrengthLoc, obj.material.emissiveStrength);
    }

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void drawPlane(unsigned int shader, unsigned int VAO, GameObject& obj) {
    drawCube(shader, VAO, obj);
}

// ==================== VẬT LIỆU CHI TIẾT ====================
Material createMaterial(glm::vec3 color, float metallic, float roughness,
    glm::vec3 emissive = glm::vec3(0.0f), float emissiveStr = 0.0f) {
    return Material(color, metallic, roughness, 1.0f, emissive, emissiveStr);
}

// ==================== TẠO SHADOW MAP ====================
struct ShadowMap {
    unsigned int FBO;
    unsigned int depthMap;
    unsigned int width, height;

    ShadowMap(unsigned int w = 2048, unsigned int h = 2048) : width(w), height(h) {
        glGenFramebuffers(1, &FBO);

        glGenTextures(1, &depthMap);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
            width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

        glBindFramebuffer(GL_FRAMEBUFFER, FBO);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "Shadow framebuffer is not complete!" << std::endl;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void bindForWriting() {
        glViewport(0, 0, width, height);
        glBindFramebuffer(GL_FRAMEBUFFER, FBO);
        glClear(GL_DEPTH_BUFFER_BIT);
    }

    void bindForReading(GLenum textureUnit) {
        glActiveTexture(textureUnit);
        glBindTexture(GL_TEXTURE_2D, depthMap);
    }
};

// ==================== HÀM TẠO VẬT THỂ ====================


// Tạo cửa ra vào 2 cánh với TAY CẦM HƯỚNG VÀO TRONG PHÒNG
void createDoubleDoor(glm::vec3 position, std::vector<GameObject>& doors, int doorIndex) {
    float angle = doorAngle[doorIndex % 2];
    bool isOpen = doorOpen[doorIndex % 2];
    
    std::cout << "=== TẠO CỬA " << doorIndex << " (Tay cầm hướng vào phòng) ===" << std::endl;
    std::cout << "Vị trí gốc: (" << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;
    
    // QUY ƯỚC:
    // - Tường phải: X dương
    // - Cửa gắn vào tường phải, mở vào trong phòng
    // - Tay cầm ở mặt TRONG cửa (hướng vào phòng)
    
    float frameWidth = 2.0f;      // Chiều rộng cửa (song song tường)
    float frameHeight = 2.2f;     // Chiều cao cửa
    float frameDepth = 0.13f;     // Độ dày khung cửa
    float doorThickness = 0.04f;  // Độ dày cánh cửa
    
    // 1. KHUNG CỬA - GẮN VÀO TƯỜNG
    // Khung nằm SÁT TƯỜNG, mặt phẳng Y-Z
    GameObject doorFrame("Door Frame " + std::to_string(doorIndex),
        position + glm::vec3(0.0f, frameHeight/2, 0.0f),
        glm::vec3(frameDepth, frameHeight, frameWidth));
    doorFrame.setMaterial(createMaterial(glm::vec3(0.5f, 0.45f, 0.4f), 0.4f, 0.6f));
    doors.push_back(doorFrame);
    
    // 2. CỬA TRÁI - XOAY 180 ĐỘ để tay cầm hướng vào trong
    float doorWidth = frameWidth / 2.0f - 0.01f;
    float doorHeight = frameHeight - 0.1f;
    
    // Vị trí cánh trái: Xoay 180 độ quanh trục Y để mặt có tay cầm hướng vào phòng
    // Bản lề ở mép TRÁI (Z âm)
    glm::vec3 leftDoorPos = position + glm::vec3(
        -frameDepth/2 + doorThickness/2,  // Lùi vào trong phòng một chút
        frameHeight/2,                    // Cùng chiều cao khung
        -frameWidth/4                     // Bên trái trung tâm
    );
    
    // XOAY 180 ĐỘ để tay cầm hướng vào trong phòng
    GameObject doorLeft("Door Left " + std::to_string(doorIndex),
        leftDoorPos,
        glm::vec3(doorThickness, doorHeight, doorWidth),
        glm::vec3(0.0f, 180.0f + angle, 0.0f)); // 180° + góc mở
    
    Material leftDoorMaterial = createMaterial(
        glm::vec3(0.6f, 0.5f, 0.4f), // Màu gỗ sáng
        0.1f, 0.65f,
        glm::vec3(0.0f),
        0.0f
    );
    doorLeft.setMaterial(leftDoorMaterial);
    doors.push_back(doorLeft);
    
    // 3. CỬA PHẢI - XOAY 180 ĐỘ để tay cầm hướng vào trong
    // Bản lề ở mép PHẢI (Z dương)
    glm::vec3 rightDoorPos = position + glm::vec3(
        -frameDepth/2 + doorThickness/2,  // Lùi vào trong phòng
        frameHeight/2,                    // Cùng chiều cao khung
        frameWidth/4                      // Bên phải trung tâm
    );
    
    GameObject doorRight("Door Right " + std::to_string(doorIndex),
        rightDoorPos,
        glm::vec3(doorThickness, doorHeight, doorWidth),
        glm::vec3(0.0f, 180.0f - angle, 0.0f)); // 180° - góc mở
    
    Material rightDoorMaterial = createMaterial(
        glm::vec3(0.6f, 0.5f, 0.4f),
        0.1f, 0.65f,
        glm::vec3(0.0f),
        0.0f
    );
    doorRight.setMaterial(rightDoorMaterial);
    doors.push_back(doorRight);
    
    // 4. TAY CẦM CỬA - MẶT TRONG (hướng vào phòng)
    float handleHeight = 1.0f; // Cao 1m từ đáy cửa
    
    // TAY CẦM CỬA TRÁI - Ở mặt TRONG cửa (X âm)
    // Vị trí: mặt trong cửa (hướng vào phòng)
    GameObject leftHandle("Left Handle Inside " + std::to_string(doorIndex),
        leftDoorPos + glm::vec3(
            -doorThickness/2,                    // Mặt trong cửa
            handleHeight - frameHeight/2,        // Cao 1m từ đáy
            -doorWidth/2 + 0.8f                 // Cách mép cửa 8cm
        ),
        glm::vec3(0.01f, 0.02f, 0.12f), // Tay cầm dài
        glm::vec3(0.0f, 180.0f + angle, 0.0f));
    
    leftHandle.setMaterial(createMaterial(
        glm::vec3(0.9f, 0.8f, 0.5f), // Vàng kim loại
        0.9f, 0.2f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(leftHandle);
    
    // NÚM TAY CẦM TRÁI
    GameObject leftKnob("Left Knob Inside " + std::to_string(doorIndex),
        leftDoorPos + glm::vec3(
            -doorThickness/2 + 0.005f,           // Nhô ra khỏi cửa
            handleHeight - frameHeight/2,
            -doorWidth/2 + 0.8f                 // Cuối tay cầm
        ),
        glm::vec3(0.02f, 0.04f, 0.04f),
        glm::vec3(0.0f, 180.0f + angle, 0.0f));
    
    leftKnob.setMaterial(createMaterial(
        glm::vec3(0.8f, 0.7f, 0.4f),
        0.8f, 0.3f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(leftKnob);
    
    // TAY CẦM CỬA PHẢI - MẶT TRONG
    GameObject rightHandle("Right Handle Inside " + std::to_string(doorIndex),
        rightDoorPos + glm::vec3(
            -doorThickness/2,                    // Mặt trong cửa
            handleHeight - frameHeight/2,        // Cao 1m từ đáy
            doorWidth/2 - 0.8f                  // Cách mép cửa 8cm
        ),
        glm::vec3(0.01f, 0.02f, 0.12f),
        glm::vec3(0.0f, 180.0f - angle, 0.0f));
    
    rightHandle.setMaterial(createMaterial(
        glm::vec3(0.9f, 0.8f, 0.5f),
        0.9f, 0.2f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(rightHandle);
    
    // NÚM TAY CẦM PHẢI
    GameObject rightKnob("Right Knob Inside " + std::to_string(doorIndex),
        rightDoorPos + glm::vec3(
            -doorThickness/2 + 0.005f,
            handleHeight - frameHeight/2,
            doorWidth/2 - 0.8f
        ),
        glm::vec3(0.02f, 0.04f, 0.04f),
        glm::vec3(0.0f, 180.0f - angle, 0.0f));
    
    rightKnob.setMaterial(createMaterial(
        glm::vec3(0.8f, 0.7f, 0.4f),
        0.8f, 0.3f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(rightKnob);
    
    // 5. Ổ KHÓA - Ở mặt TRONG cửa phải
    GameObject doorLock("Door Lock Inside " + std::to_string(doorIndex),
        rightDoorPos + glm::vec3(
            -doorThickness/2 + 0.003f,           // Sát mặt trong
            handleHeight - frameHeight/2 + 0.02f, // Cao hơn tay cầm
            doorWidth/2 - 0.16f                  // Cạnh ổ khóa
        ),
        glm::vec3(0.008f, 0.05f, 0.03f),
        glm::vec3(0.0f, 180.0f - angle, 0.0f));
    
    doorLock.setMaterial(createMaterial(
        glm::vec3(0.7f, 0.7f, 0.7f), // Bạc
        0.8f, 0.3f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(doorLock);
    
    // 6. BẢN LỀ - 3 bản lề mỗi cánh
    for (int i = 0; i < 3; i++) {
        float hingeY = 0.4f + i * 0.7f; // Phân bố đều
        
        // Bản lề cửa trái (gắn vào mép TRÁI)
        GameObject leftHinge("Left Hinge " + std::to_string(doorIndex) + "_" + std::to_string(i),
            leftDoorPos + glm::vec3(
                0.0f,                          // Giữa độ dày cửa
                hingeY - frameHeight/2,        // Vị trí dọc
                -doorWidth/2                   // Mép trái
            ),
            glm::vec3(0.04f, 0.08f, 0.02f),
            glm::vec3(0.0f, 180.0f + angle, 0.0f));
        
        leftHinge.setMaterial(createMaterial(
            glm::vec3(0.6f, 0.6f, 0.6f),
            0.7f, 0.4f,
            glm::vec3(0.0f),
            0.0f
        ));
        doors.push_back(leftHinge);
        
        // Bản lề cửa phải (gắn vào mép PHẢI)
        GameObject rightHinge("Right Hinge " + std::to_string(doorIndex) + "_" + std::to_string(i),
            rightDoorPos + glm::vec3(
                0.0f,
                hingeY - frameHeight/2,
                doorWidth/2                    // Mép phải
            ),
            glm::vec3(0.04f, 0.08f, 0.02f),
            glm::vec3(0.0f, 180.0f - angle, 0.0f));
        
        rightHinge.setMaterial(createMaterial(
            glm::vec3(0.6f, 0.6f, 0.6f),
            0.7f, 0.4f,
            glm::vec3(0.0f),
            0.0f
        ));
        doors.push_back(rightHinge);
    }
    
    // 7. PANEL TRANG TRÍ - Mặt trong cửa
    // Panel cửa trái
    GameObject leftPanel("Left Panel Inside " + std::to_string(doorIndex),
        leftDoorPos + glm::vec3(
            -doorThickness/2 + 0.002f,          // Trên bề mặt cửa
            0.0f,
            0.0f
        ),
        glm::vec3(0.001f, doorHeight * 0.8f, doorWidth * 0.8f),
        glm::vec3(0.0f, 180.0f + angle, 0.0f));
    
    leftPanel.setMaterial(createMaterial(
        glm::vec3(0.55f, 0.45f, 0.35f), // Màu gỗ đậm hơn
        0.05f, 0.7f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(leftPanel);
    
    // Panel cửa phải
    GameObject rightPanel("Right Panel Inside " + std::to_string(doorIndex),
        rightDoorPos + glm::vec3(
            -doorThickness/2 + 0.002f,
            0.0f,
            0.0f
        ),
        glm::vec3(0.001f, doorHeight * 0.8f, doorWidth * 0.8f),
        glm::vec3(0.0f, 180.0f - angle, 0.0f));
    
    rightPanel.setMaterial(createMaterial(
        glm::vec3(0.55f, 0.45f, 0.35f),
        0.05f, 0.7f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(rightPanel);
    
    // 8. BIỂN "CLASSROOM" - Phía trên cửa
    GameObject roomSign("Room Sign " + std::to_string(doorIndex),
        position + glm::vec3(
            -frameDepth/2 - 0.01f,              // Ra ngoài cửa một chút
            frameHeight + 0.15f,                // Trên đỉnh cửa
            0.0f
        ),
        glm::vec3(0.005f, 0.1f, 0.8f));
    
    roomSign.setMaterial(createMaterial(
        glm::vec3(0.9f, 0.9f, 0.9f), // Trắng
        0.1f, 0.5f,
        glm::vec3(0.0f),
        0.0f
    ));
    doors.push_back(roomSign);
    
    // 9. KHE CỬA (chỉ khi đóng)
    if (angle < 2.0f) {
        GameObject doorGap("Door Gap " + std::to_string(doorIndex),
            position + glm::vec3(
                -frameDepth/2 + doorThickness/2, // Giữa 2 cánh cửa
                frameHeight/2,
                0.0f
            ),
            glm::vec3(doorThickness * 0.8f, doorHeight, 0.003f));
        
        doorGap.setMaterial(createMaterial(
            glm::vec3(0.05f, 0.05f, 0.05f), // Đen
            0.0f, 0.9f,
            glm::vec3(0.0f),
            0.0f
        ));
        doors.push_back(doorGap);
    }
    
    std::cout << "✓ Cửa " << doorIndex << " đã tạo - Tay cầm hướng vào phòng" << std::endl;
    std::cout << "  Góc cửa trái: " << (180.0f + angle) << " độ" << std::endl;
    std::cout << "  Góc cửa phải: " << (180.0f - angle) << " độ" << std::endl;
    std::cout << "================================" << std::endl;
}

// Tạo cửa sổ 3 cánh trượt ngang
void createThreePanelWindow(glm::vec3 position, std::vector<GameObject>& windows, int windowIndex) {
    float slidePos = windowSlideCurrent[windowIndex]; // Sử dụng current position

    // KHUNG CỬA SỔ
    GameObject windowFrame("Window Frame " + std::to_string(windowIndex),
        position,
        glm::vec3(0.1f, 2.0f, 3.0f));
    windowFrame.setMaterial(createMaterial(glm::vec3(0.85f, 0.85f, 0.88f), 0.8f, 0.4f));
    windows.push_back(windowFrame);

    // CÁNH CỐ ĐỊNH TRÁI
    GameObject windowLeftGlass("Window Left Glass " + std::to_string(windowIndex),
        position + glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.01f, 1.8f, 0.95f));
    windowLeftGlass.setMaterial(createMaterial(glm::vec3(0.7f, 0.8f, 0.9f), 0.0f, 0.05f));
    windowLeftGlass.material.ao = 0.3f;
    windows.push_back(windowLeftGlass);

    // CÁNH TRƯỢT NGANG GIỮA
    float maxSlideDistance = 0.95f; // Khoảng cách trượt tối đa
    float actualSlide = slidePos * maxSlideDistance;

    GameObject windowMiddleGlass("Window Middle Glass " + std::to_string(windowIndex),
        position + glm::vec3(0.0f, 0.0f, actualSlide), // Trượt ngang
        glm::vec3(0.01f, 1.8f, 0.95f));
    windowMiddleGlass.setMaterial(createMaterial(glm::vec3(0.7f, 0.8f, 0.9f), 0.0f, 0.05f));
    windowMiddleGlass.material.ao = 0.3f;
    windows.push_back(windowMiddleGlass);

    // CÁNH CỐ ĐỊNH PHẢI
    GameObject windowRightGlass("Window Right Glass " + std::to_string(windowIndex),
        position + glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(0.01f, 1.8f, 0.95f));
    windowRightGlass.setMaterial(createMaterial(glm::vec3(0.7f, 0.8f, 0.9f), 0.0f, 0.05f));
    windowRightGlass.material.ao = 0.3f;
    windows.push_back(windowRightGlass);

    // KHUNG CHO CÁNH TRƯỢT (di chuyển cùng cánh)
    float glassWidth = 0.95f;
    float frameThickness = 0.05f;

    // Khung trên cánh trượt
    GameObject topFrameMiddle("Window Top Frame Middle " + std::to_string(windowIndex),
        position + glm::vec3(0.075f, 0.9f, actualSlide),
        glm::vec3(frameThickness, frameThickness, glassWidth + 0.05f));
    topFrameMiddle.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.7f, 0.4f));
    windows.push_back(topFrameMiddle);

    // Khung dưới cánh trượt
    GameObject bottomFrameMiddle("Window Bottom Frame Middle " + std::to_string(windowIndex),
        position + glm::vec3(0.075f, -0.9f, actualSlide),
        glm::vec3(frameThickness, frameThickness, glassWidth + 0.05f));
    bottomFrameMiddle.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.7f, 0.4f));
    windows.push_back(bottomFrameMiddle);

    // TAY NẮM CÁNH TRƯỢT (di chuyển cùng)
    GameObject windowHandle("Window Handle " + std::to_string(windowIndex),
        position + glm::vec3(0.1f, 0.0f, actualSlide),
        glm::vec3(0.15f, 0.02f, 0.02f));
    windowHandle.setMaterial(createMaterial(glm::vec3(0.9f, 0.9f, 0.9f), 0.8f, 0.3f));
    windows.push_back(windowHandle);

    // KHUNG CỐ ĐỊNH CHO CÁNH TRÁI
    GameObject leftFrameLeft("Window Left Frame Fixed " + std::to_string(windowIndex),
        position + glm::vec3(0.075f, 0.0f, -1.0f - glassWidth / 2 + 0.025f),
        glm::vec3(frameThickness, 1.8f, frameThickness));
    leftFrameLeft.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.7f, 0.4f));
    windows.push_back(leftFrameLeft);

    GameObject rightFrameLeft("Window Right Frame Fixed " + std::to_string(windowIndex),
        position + glm::vec3(0.075f, 0.0f, -1.0f + glassWidth / 2 - 0.025f),
        glm::vec3(frameThickness, 1.8f, frameThickness));
    rightFrameLeft.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.7f, 0.4f));
    windows.push_back(rightFrameLeft);

    // KHUNG CỐ ĐỊNH CHO CÁNH PHẢI
    GameObject leftFrameRight("Window Left Frame Fixed " + std::to_string(windowIndex) + "_right",
        position + glm::vec3(0.075f, 0.0f, 1.0f - glassWidth / 2 + 0.025f),
        glm::vec3(frameThickness, 1.8f, frameThickness));
    leftFrameRight.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.7f, 0.4f));
    windows.push_back(leftFrameRight);

    GameObject rightFrameRight("Window Right Frame Fixed " + std::to_string(windowIndex) + "_right",
        position + glm::vec3(0.075f, 0.0f, 1.0f + glassWidth / 2 - 0.025f),
        glm::vec3(frameThickness, 1.8f, frameThickness));
    rightFrameRight.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.7f, 0.4f));
    windows.push_back(rightFrameRight);

    // THANH RÃNH TRƯỢT
    GameObject windowRail("Window Rail " + std::to_string(windowIndex),
        position + glm::vec3(0.08f, -0.95f, 0.0f),
        glm::vec3(0.03f, 0.05f, 3.0f));
    windowRail.setMaterial(createMaterial(glm::vec3(0.3f, 0.3f, 0.3f), 0.9f, 0.3f));
    windows.push_back(windowRail);
}

// Tạo đèn LED
void createLEDLight(glm::vec3 position, std::vector<GameObject>& lights, int lightIndex) {
    bool isOn = lightsOn[lightIndex % 9];

    // Hộp đèn LED dài
    GameObject lightBox("LED Light Box " + std::to_string(lightIndex),
        position,
        glm::vec3(1.5f, 0.08f, 0.1f));
    lightBox.setMaterial(createMaterial(glm::vec3(0.95f, 0.95f, 0.95f), 0.6f, 0.3f));
    lights.push_back(lightBox);

    // Bộ phận phát sáng LED
    GameObject lightSource("LED Light Source " + std::to_string(lightIndex),
        position,
        glm::vec3(1.45f, 0.04f, 0.25f));
    lightSource.setMaterial(createMaterial(
        glm::vec3(1.0f, 1.0f, 0.95f),
        0.0f, 0.2f,
        isOn ? glm::vec3(1.0f, 1.0f, 0.9f) : glm::vec3(0.0f),
        isOn ? 4.0f * lightIntensity : 0.0f));
    lights.push_back(lightSource);

    // Thanh treo
    GameObject lightHanger("Light Hanger " + std::to_string(lightIndex),
        position + glm::vec3(0.0f, 0.2f, 0.0f),
        glm::vec3(0.05f, 0.4f, 0.05f));
    lightHanger.setMaterial(createMaterial(glm::vec3(0.3f, 0.3f, 0.3f), 0.8f, 0.3f));
    lights.push_back(lightHanger);
}

// Tạo bục giảng
void createPodium(glm::vec3 position, std::vector<GameObject>& podiums) {
    // Thân bục
    GameObject podiumBody("Podium Body",
        position,
        glm::vec3(11.0f, 0.35f, 4.0f));
    podiumBody.setMaterial(createMaterial(glm::vec3(0.4f, 0.35f, 0.3f), 0.1f, 0.7f));
    podiums.push_back(podiumBody);

    // Mặt bục
    GameObject podiumTop("Podium Top",
        position + glm::vec3(0.0f, 0.185f, 0.0f),
        glm::vec3(3.0f, 0.02f, 4.0f));
    podiumTop.setMaterial(createMaterial(glm::vec3(0.5f, 0.45f, 0.4f), 0.2f, 0.6f));
    podiums.push_back(podiumTop);

    // Viền bục
    GameObject podiumEdge("Podium Edge",
        position + glm::vec3(0.0f, 0.2f, 0.0f),
        glm::vec3(11.0f, 0.03f, 4.0f));
    podiumEdge.setMaterial(createMaterial(glm::vec3(0.3f, 0.25f, 0.2f), 0.3f, 0.7f));
    podiums.push_back(podiumEdge);
}

// Tạo bàn giáo viên
void createTeacherDesk(glm::vec3 position, std::vector<GameObject>& desks) {
    // Mặt bàn chính (1.6m x 0.7m)
    GameObject deskTop("Teacher Desk Top",
        position + glm::vec3(0.0f, 0.75f, 0.0f),
        glm::vec3(1.6f, 0.05f, 0.7f));
    deskTop.setMaterial(createMaterial(glm::vec3(0.55f, 0.45f, 0.35f), 0.1f, 0.6f));
    desks.push_back(deskTop);

    // THÂN BÀN - PHẦN TỦ BÊN TRÁI (0.6m rộng)
    GameObject cabinetBody("Teacher Desk Cabinet",
        position + glm::vec3(-0.4f, 0.375f, 0.0f), // Dịch sang trái
        glm::vec3(0.6f, 0.75f, 0.6f));
    cabinetBody.setMaterial(createMaterial(glm::vec3(0.5f, 0.4f, 0.3f), 0.1f, 0.7f));
    desks.push_back(cabinetBody);

    // CỬA TỦ BÊN TRÁI - MỞ RA NGOÀI
    GameObject cabinetDoor("Cabinet Door",
        position + glm::vec3(-0.7f, 0.375f, 0.0f), // Vị trí ban đầu
        glm::vec3(0.02f, 0.7f, 0.55f),
        glm::vec3(0.0f, -cabinetDoorAngle[0], 0.0f)); // Mở ra ngoài
    cabinetDoor.setMaterial(createMaterial(glm::vec3(0.45f, 0.35f, 0.25f), 0.2f, 0.7f));
    desks.push_back(cabinetDoor);

    // TAY NẮM TỦ
    GameObject cabinetHandle("Cabinet Handle",
        position + glm::vec3(-0.71f, 0.375f, 0.0f), // Gắn vào cửa
        glm::vec3(0.01f, 0.02f, 0.08f),
        glm::vec3(0.0f, -cabinetDoorAngle[0], 0.0f));
    cabinetHandle.setMaterial(createMaterial(glm::vec3(0.8f, 0.7f, 0.5f), 0.8f, 0.3f));
    desks.push_back(cabinetHandle);

    // NGĂN KÉO BÊN TRÁI (ra vào)
    GameObject drawer("Teacher Desk Drawer",
        position + glm::vec3(-0.3f + drawerOpenness * 0.2f, 0.25f, 0.0f), // Di chuyển sang phải
        glm::vec3(0.3f, 0.1f, 0.4f));
    drawer.setMaterial(createMaterial(glm::vec3(0.35f, 0.3f, 0.25f), 0.3f, 0.6f));
    desks.push_back(drawer);

    // TAY NẮM NGĂN KÉO
    GameObject drawerHandle("Drawer Handle",
        position + glm::vec3(-0.3f + drawerOpenness * 0.2f, 0.25f, 0.21f),
        glm::vec3(0.08f, 0.02f, 0.02f));
    drawerHandle.setMaterial(createMaterial(glm::vec3(0.7f, 0.6f, 0.4f), 0.7f, 0.4f));
    desks.push_back(drawerHandle);

    // PHẦN KHOẢNG TRỐNG BÊN PHẢI (không có tủ)
    // Chỉ cần chân bàn, không có thân tủ

    // 4 CHÂN BÀN (kim loại)
    std::vector<glm::vec3> legPositions = {
        glm::vec3(-0.65f, 0.0f, -0.3f),  // Trước trái
        glm::vec3(-0.65f, 0.0f, 0.3f),   // Sau trái
        glm::vec3(0.65f, 0.0f, -0.3f),   // Trước phải
        glm::vec3(0.65f, 0.0f, 0.3f)     // Sau phải
    };

    for (int i = 0; i < 4; i++) {
        GameObject leg("Teacher Desk Leg " + std::to_string(i),
            position + legPositions[i],
            glm::vec3(0.05f, 1.5f, 0.05f));
        leg.setMaterial(createMaterial(glm::vec3(0.7f, 0.7f, 0.7f), 0.8f, 0.3f));
        desks.push_back(leg);
    }

    // THANH ĐỠ CHỮA THẬP Ở CHÂN
    for (int i = 0; i < 2; i++) {
        GameObject crossbar("Crossbar " + std::to_string(i),
            position + glm::vec3(0.0f, 0.4f, (i == 0 ? -0.3f : 0.3f)),
            glm::vec3(1.3f, 0.03f, 0.03f));
        crossbar.setMaterial(createMaterial(glm::vec3(0.6f, 0.6f, 0.6f), 0.7f, 0.4f));
        desks.push_back(crossbar);
    }
}
// Tạo ghế giáo viên
void createTeacherChair(glm::vec3 position, std::vector<GameObject>& chairs) {
    // Đế ghế
    GameObject chairBase("Teacher Chair Base",
        position,
        glm::vec3(0.5f, 0.05f, 0.5f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    chairBase.setMaterial(createMaterial(glm::vec3(0.15f, 0.15f, 0.15f), 0.8f, 0.3f));
    chairs.push_back(chairBase);

    // Trục ghế
    GameObject chairSpindle("Teacher Chair Spindle",
        position + glm::vec3(0.0f, 0.1f, 0.0f),
        glm::vec3(0.08f, 0.2f, 0.08f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    chairSpindle.setMaterial(createMaterial(glm::vec3(0.8f, 0.8f, 0.8f), 0.9f, 0.2f));
    chairs.push_back(chairSpindle);

    // Cột ghế
    GameObject chairColumn("Teacher Chair Column",
        position + glm::vec3(0.0f, 0.3f, 0.0f),
        glm::vec3(0.06f, 0.6f, 0.06f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    chairColumn.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.7f, 0.4f));
    chairs.push_back(chairColumn);

    // Mặt ghế
    GameObject chairSeat("Teacher Chair Seat",
        position + glm::vec3(0.0f, 0.7f, 0.0f),
        glm::vec3(0.5f, 0.08f, 0.5f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    chairSeat.setMaterial(createMaterial(glm::vec3(0.3f, 0.2f, 0.15f), 0.1f, 0.6f));
    chairs.push_back(chairSeat);

    // Đệm ghế
    GameObject chairCushion("Teacher Chair Cushion",
        position + glm::vec3(0.0f, 0.74f, 0.0f),
        glm::vec3(0.45f, 0.04f, 0.45f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    chairCushion.setMaterial(createMaterial(glm::vec3(0.8f, 0.6f, 0.4f), 0.0f, 0.8f));
    chairs.push_back(chairCushion);

    // Lưng ghế
    GameObject chairBack("Teacher Chair Back",
        position + glm::vec3(0.0f, 1.1f, -0.2f),
        glm::vec3(0.5f, 0.7f, 0.05f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    chairBack.setMaterial(createMaterial(glm::vec3(0.3f, 0.2f, 0.15f), 0.1f, 0.7f));
    chairs.push_back(chairBack);

    // Đệm lưng
    GameObject backCushion("Teacher Back Cushion",
        position + glm::vec3(0.0f, 1.1f, -0.22f),
        glm::vec3(0.45f, 0.65f, 0.03f),
        glm::vec3(0.0f, teacherChairRotation, 0.0f));
    backCushion.setMaterial(createMaterial(glm::vec3(0.9f, 0.7f, 0.5f), 0.0f, 0.8f));
    chairs.push_back(backCushion);
}

// Tạo bộ bàn ghế học sinh

void createStudentDeskChair(glm::vec3 position, std::vector<GameObject>& desks, int deskIndex) {
    // Mặt bàn (dài 4m, sâu 0.5m, cao 0.05m)
    GameObject deskTop("Student Desk Top " + std::to_string(deskIndex),
        position + glm::vec3(0.0f, 0.75f, 0.0f),
        glm::vec3(3.2f, 0.05f, 0.5f)); 
    deskTop.setMaterial(createMaterial(glm::vec3(0.55f, 0.45f, 0.35f), 0.1f, 0.6f));
    desks.push_back(deskTop);

    // 4 CHÂN BÀN (2 trước, 2 sau)
    float tableLength = 3.2f; // Chiều dài bàn
    float tableDepth = 0.5f;  // Chiều sâu bàn
    float legHeight = 1.5f;  // Chiều cao chân bàn

    // Vị trí 4 chân bàn (tính từ tâm bàn)
    std::vector<glm::vec3> tableLegPositions = {
        glm::vec3(-tableLength / 2 + 0.2f, 0.0f, -tableDepth / 2 + 0.1f),  // Trước trái
        glm::vec3(tableLength / 2 - 0.2f, 0.0f, -tableDepth / 2 + 0.1f),   // Trước phải
        glm::vec3(-tableLength / 2 + 0.2f, 0.0f, tableDepth / 2 - 0.1f),   // Sau trái
        glm::vec3(tableLength / 2 - 0.2f, 0.0f, tableDepth / 2 - 0.1f)     // Sau phải
    };

    for (int i = 0; i < 4; i++) {
        GameObject tableLeg("Table Leg " + std::to_string(deskIndex * 4 + i),
            position + tableLegPositions[i],
            glm::vec3(0.04f, legHeight, 0.04f)); // Chân vuông 4cm
        tableLeg.setMaterial(createMaterial(glm::vec3(0.3f, 0.3f, 0.3f), 0.6f, 0.4f));
        desks.push_back(tableLeg);
    }

    // THANH NGANG NỐI CHÂN (tùy chọn, tạo độ cứng)
    for (int i = 0; i < 2; i++) {
        // Thanh ngang phía trước
        GameObject frontBar("Front Bar " + std::to_string(deskIndex * 2 + i),
            position + glm::vec3(0.0f, 0.15f, -tableDepth / 2 + 0.1f),
            glm::vec3(tableLength - 0.4f, 0.03f, 0.03f));
        frontBar.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.7f, 0.4f));
        desks.push_back(frontBar);

        // Thanh ngang phía sau
        GameObject backBar("Back Bar " + std::to_string(deskIndex * 2 + i),
            position + glm::vec3(0.0f, 0.15f, tableDepth / 2 - 0.1f),
            glm::vec3(tableLength - 0.4f, 0.03f, 0.03f));
        backBar.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.7f, 0.4f));
        desks.push_back(backBar);
    }

    // GHẾ DÀI (4m, không có tựa lưng)
    float chairLength = 3.2f; // Chiều dài ghế
    float chairDepth = 0.4f;  // Chiều sâu ghế
    float chairSeatHeight = 0.5f; // Chiều cao mặt ghế

    GameObject longChairSeat("Long Chair Seat " + std::to_string(deskIndex),
        position + glm::vec3(0.0f, chairSeatHeight, tableDepth / 2 + chairDepth / 2 + 0.05f),
        glm::vec3(chairLength, 0.05f, chairDepth)); // Dài 4m, cao 0.05m, sâu 0.4m
    longChairSeat.setMaterial(createMaterial(glm::vec3(0.15f, 0.25f, 0.4f), 0.1f, 0.7f));
    desks.push_back(longChairSeat);

    // 4 CHÂN GHẾ (2 trước, 2 sau)
    float chairLegHeight = 1.0f; // Chiều cao chân ghế

    // Vị trí 4 chân ghế (tính từ tâm ghế)
    std::vector<glm::vec3> chairLegPositions = {
        glm::vec3(-chairLength / 2 + 0.2f, 0.0f, tableDepth / 2 + chairDepth / 2 - 0.1f),  // Trước trái
        glm::vec3(chairLength / 2 - 0.2f, 0.0f, tableDepth / 2 + chairDepth / 2 - 0.1f),   // Trước phải
        glm::vec3(-chairLength / 2 + 0.2f, 0.0f, tableDepth / 2 + chairDepth / 2 + 0.1f),  // Sau trái
        glm::vec3(chairLength / 2 - 0.2f, 0.0f, tableDepth / 2 + chairDepth / 2 + 0.1f)    // Sau phải
    };

    for (int i = 0; i < 4; i++) {
        GameObject chairLeg("Chair Leg " + std::to_string(deskIndex * 4 + i),
            position + chairLegPositions[i],
            glm::vec3(0.04f, chairLegHeight, 0.04f)); // Chân vuông 4cm
        chairLeg.setMaterial(createMaterial(glm::vec3(0.3f, 0.3f, 0.3f), 0.6f, 0.4f));
        desks.push_back(chairLeg);
    }

    // THANH NGANG CHÂN GHẾ
    for (int i = 0; i < 2; i++) {
        // Thanh ngang phía trước ghế
        GameObject chairFrontBar("Chair Front Bar " + std::to_string(deskIndex * 2 + i),
            position + glm::vec3(0.0f, 0.1f, tableDepth / 2 + chairDepth / 2 - 0.1f),
            glm::vec3(chairLength - 0.4f, 0.03f, 0.03f));
        chairFrontBar.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.7f, 0.4f));
        desks.push_back(chairFrontBar);

        // Thanh ngang phía sau ghế
        GameObject chairBackBar("Chair Back Bar " + std::to_string(deskIndex * 2 + i),
            position + glm::vec3(0.0f, 0.1f, tableDepth / 2 + chairDepth / 2 + 0.1f),
            glm::vec3(chairLength - 0.4f, 0.03f, 0.03f));
        chairBackBar.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.7f, 0.4f));
        desks.push_back(chairBackBar);
    }
}

// Thay thế toàn bộ hàm createHorizontalAircon bằng hàm mới này
void createHorizontalAircon(glm::vec3 position, std::vector<GameObject>& aircons, int airconIndex) {
    bool isOn = airconOn[airconIndex % 3];
    float louverAngle = airconLouverAngle[airconIndex % 3];

    // XOAY 90 ĐỘ ĐỂ NẰM NGANG DỌC TƯỜNG
    // Thân máy điều hòa (nằm ngang dọc tường)
    GameObject airconBody("Aircon Body " + std::to_string(airconIndex),
        position,
        glm::vec3(0.5f, 0.3f, 2.0f)); // ĐẢO CHIỀU: (dài, cao, sâu) → (sâu, cao, dài)
    airconBody.setMaterial(createMaterial(glm::vec3(0.96f, 0.96f, 0.97f), 0.7f, 0.3f));
    aircons.push_back(airconBody);

    // Lưới tản nhiệt (mặt trước hướng vào phòng)
    GameObject airconGrill("Aircon Grill " + std::to_string(airconIndex),
        position + glm::vec3(0.25f, 0.0f, 0.0f), // Dịch ra phía trước
        glm::vec3(0.01f, 0.25f, 1.95f)); // Xoay 90 độ
    airconGrill.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.8f, 0.4f));
    aircons.push_back(airconGrill);

    // Cánh tản nhiệt (5 cánh) - XOAY 90 ĐỘ
    for (int i = 0; i < 5; i++) {
        float offset = (static_cast<float>(i) - 2.0f) * 0.3f;

        GameObject airconLouver("Aircon Louver " + std::to_string(airconIndex * 5 + i),
            position + glm::vec3(0.26f, offset, 0.0f), // Đổi vị trí
            glm::vec3(0.12f, 0.02f, 0.25f), // Xoay 90 độ
            glm::vec3(louverAngle, 0.0f, 0.0f)); // Xoay quanh trục X
        airconLouver.setMaterial(createMaterial(
            isOn ? glm::vec3(0.85f, 0.9f, 1.0f) : glm::vec3(0.5f, 0.5f, 0.5f),
            0.4f, 0.5f,
            isOn ? glm::vec3(0.2f, 0.3f, 0.4f) : glm::vec3(0.0f),
            isOn ? 0.3f : 0.0f));
        aircons.push_back(airconLouver);
    }

    // ĐÈN BÁO HIỆU (hướng vào phòng, nằm dưới góc phải)
    GameObject airconLight("Aircon Light " + std::to_string(airconIndex),
        position + glm::vec3(0.26f, -0.1f, 0.8f), // Dưới góc phải
        glm::vec3(0.02f, 0.05f, 0.05f)); // Điều chỉnh kích thước
    airconLight.setMaterial(createMaterial(
        glm::vec3(1.0f, 0.0f, 0.0f), // Luôn màu đỏ
        0.0f, 0.5f,
        isOn ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.3f, 0.0f, 0.0f), // Phát sáng khi bật
        isOn ? 2.0f : 0.5f)); // Sáng mạnh khi bật, mờ khi tắt
    aircons.push_back(airconLight);

    // Thêm màn hình hiển thị nhiệt độ
    GameObject airconDisplay("Aircon Display " + std::to_string(airconIndex),
        position + glm::vec3(0.26f, 0.1f, 0.8f), // Trên góc phải
        glm::vec3(0.01f, 0.08f, 0.12f));
    airconDisplay.setMaterial(createMaterial(
        glm::vec3(0.1f, 0.1f, 0.1f),
        0.0f, 0.3f,
        isOn ? glm::vec3(0.0f, 0.5f, 0.1f) : glm::vec3(0.0f, 0.1f, 0.0f), // Xanh khi bật
        isOn ? 1.0f : 0.2f));
    aircons.push_back(airconDisplay);
}// Tạo quạt trần

void createCeilingFan(glm::vec3 position, std::vector<GameObject>& fans, int fanIndex) {
    // Đế treo trần
    GameObject fanMount("Fan Mount " + std::to_string(fanIndex),
        position + glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.1f, 0.3f, 0.1f));
    fanMount.setMaterial(createMaterial(glm::vec3(0.15f, 0.15f, 0.15f), 0.8f, 0.3f));
    fans.push_back(fanMount);

    // Đĩa tròn
    GameObject fanDisc("Fan Disc " + std::to_string(fanIndex),
        position + glm::vec3(0.0f, -0.2f, 0.0f),
        glm::vec3(0.2f, 0.05f, 0.2f),
        glm::vec3(0.0f, fanRotation[fanIndex], 0.0f));
    fanDisc.setMaterial(createMaterial(glm::vec3(0.2f, 0.2f, 0.2f), 0.8f, 0.3f));
    fans.push_back(fanDisc);

    // 3 cánh quạt
    for (int i = 0; i < 3; i++) {
        //float angle = i * 120.0f + fanRotation[fanIndex];

        GameObject fanBlade("Fan Blade " + std::to_string(fanIndex * 3 + i),
            position + glm::vec3(0.0f, -0.2f, 0.0f),
            glm::vec3(0.05f, 0.005f, 1.5f), // Thay từ 0.8f → 1.5f
            glm::vec3(1.0f, 0.0f, 0.0f));
        fanBlade.setMaterial(createMaterial(glm::vec3(0.95f, 0.95f, 0.95f), 0.7f, 0.3f));
        fans.push_back(fanBlade);

        // Bo tròn đầu cánh
        GameObject bladeTip("Blade Tip " + std::to_string(fanIndex * 3 + i),
            position + glm::vec3(0.0f, -0.2f, 0.0f),
            glm::vec3(0.05f, 0.01f, 0.2f), // Thay từ 0.1f → 0.2f
            glm::vec3(12.0f, 0.0f, 0.0f));
        bladeTip.setMaterial(createMaterial(glm::vec3(0.9f, 0.9f, 0.9f), 0.6f, 0.4f));
        fans.push_back(bladeTip);
    }

    // Động cơ
    GameObject fanMotor("Fan Motor " + std::to_string(fanIndex),
        position + glm::vec3(0.0f, -0.22f, 0.0f),
        glm::vec3(0.15f, 0.1f, 0.15f),
        glm::vec3(0.0f, fanRotation[fanIndex], 0.0f));
    fanMotor.setMaterial(createMaterial(glm::vec3(0.25f, 0.25f, 0.25f), 0.9f, 0.2f));
    fans.push_back(fanMotor);
}


// Tạo rèm cửa
void createRollerCurtain(glm::vec3 position, std::vector<GameObject>& curtains, int curtainIndex) {
    float openness = curtainPosition[curtainIndex]; // 0.0 = đóng (rèm trong hộp), 1.0 = mở (rèm xuống hết)
    float maxCurtainLength = 2.2f; // Chiều dài tối đa của rèm

    // 1. HỘP RÈM (ROLLER BOX)
    GameObject rollerBox("Roller Box " + std::to_string(curtainIndex),
        position + glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.25f, 0.25f, 3.2f)); // Hộp dài 3.2m
    rollerBox.setMaterial(createMaterial(glm::vec3(0.7f, 0.6f, 0.5f), 0.6f, 0.4f));
    curtains.push_back(rollerBox);

    // 2. PHẦN RÈM ĐÃ CUỘN TRONG HỘP
    float rolledHeight = 0.18f; // Chiều cao vải cuộn
    GameObject rolledCurtain("Rolled Curtain " + std::to_string(curtainIndex),
        position + glm::vec3(0.0f, -0.125f, 0.0f),
        glm::vec3(0.23f, rolledHeight * (1.0f - openness), 3.1f)); // Chiều cao thay đổi
    rolledCurtain.setMaterial(createMaterial(glm::vec3(0.4f, 0.35f, 0.3f), 0.3f, 0.6f));
    curtains.push_back(rolledCurtain);

    // 3. PHẦN RÈM ĐANG TREO (tính toán theo độ mở)
    float visibleLength = maxCurtainLength * openness;

    if (visibleLength > 0.01f) {
        // Tạo 3-4 đoạn rèm để có vải mềm mại
        for (int i = 0; i < 4; i++) {
            float segmentLength = visibleLength / 4.0f;
            float yOffset = -0.125f - (i * segmentLength) - (segmentLength / 2.0f);

            // Tạo hiệu ứng lượn sóng nhẹ cho rèm
            float waveOffset = sin(glm::radians(i * 90.0f)) * 0.03f;

            GameObject curtainSegment("Curtain Segment " + std::to_string(curtainIndex) + "_" + std::to_string(i),
                position + glm::vec3(waveOffset, yOffset, 0.0f),
                glm::vec3(0.01f, segmentLength, 3.0f));

            // Màu sắc thay đổi theo độ cao (nhạt dần xuống dưới)
            float colorFactor = 1.0f - (i * 0.15f);
            glm::vec3 color = glm::vec3(0.85f * colorFactor, 0.8f * colorFactor, 0.75f * colorFactor);
            curtainSegment.setMaterial(createMaterial(color, 0.0f, 0.8f));
            curtains.push_back(curtainSegment);
        }

        // 4. THANH KÉO CUỐI RÈM
        GameObject curtainBar("Curtain Bar " + std::to_string(curtainIndex),
            position + glm::vec3(0.0f, -0.125f - visibleLength, 0.0f),
            glm::vec3(0.03f, 0.03f, 3.1f));
        curtainBar.setMaterial(createMaterial(glm::vec3(0.6f, 0.5f, 0.4f), 0.5f, 0.5f));
        curtains.push_back(curtainBar);
    }

    // 5. DÂY KÉO
    GameObject curtainCord("Curtain Cord " + std::to_string(curtainIndex),
        position + glm::vec3(0.12f, -0.125f - visibleLength, 1.5f),
        glm::vec3(0.008f, visibleLength + 0.125f, 0.008f));
    curtainCord.setMaterial(createMaterial(glm::vec3(0.8f, 0.8f, 0.7f), 0.2f, 0.7f));
    curtains.push_back(curtainCord);
}

// Tạo màn chiếu
void createProjectorScreen(glm::vec3 position, std::vector<GameObject>& screens) {
    float screenHeight = projectorScreenHeight; // 0.0 = thu, 1.0 = mở hoàn toàn

    // DEBUG: In thông tin để kiểm tra
    std::cout << "=== Creating Projector Screen ===" << std::endl;
    std::cout << "Height: " << screenHeight << std::endl;
    std::cout << "Position: (" << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;

    // 1. HỘP MÀN CHIẾU (nằm ngang trên tường)
    GameObject screenCase("Projector Screen Case",
        position,
        glm::vec3(3.2f, 0.3f, 0.3f)); // ĐÃ ĐỔI: X=3.2m (rộng), Y=0.3m (cao), Z=0.3m (sâu)
    screenCase.setMaterial(createMaterial(
        glm::vec3(0.25f, 0.25f, 0.25f), // Màu xám đen
        0.7f,  // metallic
        0.4f   // roughness
    ));
    screens.push_back(screenCase);

    // 2. MÀN ĐÃ CUỘN TRONG HỘP (phần chưa thả xuống)
    float rolledDepth = 0.25f; // Chiều sâu cuộn vải
    GameObject rolledScreen("Rolled Screen",
        position + glm::vec3(0.0f, 0.0f, 0.12f), // Dịch ra phía trước một chút
        glm::vec3(3.1f, 0.25f, rolledDepth * (1.0f - screenHeight))); // ĐÃ ĐỔI: X=3.1m, Y=0.25m
    rolledScreen.setMaterial(createMaterial(
        glm::vec3(0.15f, 0.15f, 0.15f), // Màu đen
        0.3f,  // metallic
        0.5f   // roughness
    ));
    screens.push_back(rolledScreen);

    // 3. MÀN CHIẾU ĐANG TREO (phần đã thả xuống - QUAN TRỌNG: ĐỔI TRỤC!)
    float maxScreenHeight = 2.2f; // Chiều cao tối đa khi mở hoàn toàn (từ trần xuống)
    float visibleScreenHeight = maxScreenHeight * screenHeight;

    std::cout << "Visible height: " << visibleScreenHeight << "m" << std::endl;

    if (visibleScreenHeight > 0.01f) {
        // TÍNH TOÁN VỊ TRÍ: Màn chiếu treo thẳng đứng từ hộp xuống
        float screenTop = position.y - 0.15f; // Đáy hộp
        float screenCenterY = screenTop - (visibleScreenHeight / 2.0f);

        // MÀN CHIẾU CHÍNH - QUAN TRỌNG: X là chiều rộng, Y là chiều cao, Z rất mỏng
        GameObject screen("Projector Screen",
            glm::vec3(position.x, screenCenterY, position.z + 0.13f), // Dịch ra trước bảng
            glm::vec3(3.0f, visibleScreenHeight, 0.005f)); // X=rộng, Y=cao, Z=mỏng

        // Vật liệu màn chiếu
        Material screenMat = createMaterial(
            glm::vec3(0.95f, 0.95f, 0.95f), // Trắng sáng
            0.0f,   // Không kim loại
            0.6f    // Độ nhám vừa cho bề mặt màn
        );

        // Hiệu ứng khi máy chiếu bật
        if (projectorOn) {
            screenMat.emissive = glm::vec3(0.15f, 0.15f, 0.2f); // Ánh xanh nhẹ
            screenMat.emissiveStrength = 0.8f;
        }

        screen.setMaterial(screenMat);
        screens.push_back(screen);

        // 4. VIỀN MÀN CHIẾU (khung đen xung quanh)
        GameObject screenFrame("Screen Frame",
            glm::vec3(position.x, screenCenterY, position.z + 0.135f), // Ra trước màn một chút
            glm::vec3(3.1f, visibleScreenHeight + 0.1f, 0.02f));
        screenFrame.setMaterial(createMaterial(
            glm::vec3(0.05f, 0.05f, 0.05f), // Đen
            0.2f,  // metallic
            0.7f   // roughness
        ));
        screens.push_back(screenFrame);

        // 5. THANH NẶNG Ở CUỐI MÀN
        GameObject screenWeightBar("Screen Weight Bar",
            glm::vec3(position.x, screenTop - visibleScreenHeight, position.z + 0.13f),
            glm::vec3(3.0f, 0.05f, 0.05f));
        screenWeightBar.setMaterial(createMaterial(
            glm::vec3(0.35f, 0.35f, 0.35f), // Xám
            0.6f,  // metallic
            0.5f   // roughness
        ));
        screens.push_back(screenWeightBar);
    }

    // 6. DÂY KÉO Ở BÊN PHẢI
    if (visibleScreenHeight > 0.01f) {
        // Dây kéo chính
        GameObject screenCord("Screen Cord",
            glm::vec3(position.x + 1.5f, position.y - 0.15f - (visibleScreenHeight / 2.0f),
                position.z + 0.14f),
            glm::vec3(0.01f, visibleScreenHeight + 0.15f, 0.01f));
        screenCord.setMaterial(createMaterial(
            glm::vec3(0.7f, 0.7f, 0.6f), // Màu vàng nhạt
            0.1f,  // metallic
            0.8f   // roughness
        ));
        screens.push_back(screenCord);

        // Nút kéo ở cuối dây
        GameObject cordKnob("Cord Knob",
            glm::vec3(position.x + 1.5f, position.y - 0.15f - visibleScreenHeight,
                position.z + 0.14f),
            glm::vec3(0.04f, 0.04f, 0.04f));
        cordKnob.setMaterial(createMaterial(
            glm::vec3(0.8f, 0.7f, 0.4f), // Màu đồng
            0.8f,  // metallic
            0.3f   // roughness
        ));
        screens.push_back(cordKnob);
    }

    // 7. GÓC TREO Ở 2 BÊN
    for (int side = -1; side <= 1; side += 2) {
        GameObject mountingBracket("Mounting Bracket " + std::to_string((side + 1) / 2),
            glm::vec3(position.x + (side * 1.5f), position.y, position.z),
            glm::vec3(0.08f, 0.12f, 0.1f));
        mountingBracket.setMaterial(createMaterial(
            glm::vec3(0.5f, 0.5f, 0.5f), // Xám
            0.8f,  // metallic
            0.4f   // roughness
        ));
        screens.push_back(mountingBracket);
    }

    std::cout << "Created " << screens.size() << " screen objects" << std::endl;
    std::cout << "=================================" << std::endl;
}

// Tạo bảng đen
void createBlackboard(glm::vec3 position, std::vector<GameObject>& boards) {
    // Bảng đen chính
    GameObject blackboard("Blackboard",
        position,
        glm::vec3(9.0f, 2.25f, 0.02f));
    blackboard.setMaterial(createMaterial(glm::vec3(0.05f, 0.05f, 0.05f), 0.0f, 0.95f));
    boards.push_back(blackboard);

    // Khung bảng
    GameObject boardFrame("Blackboard Frame",
        position + glm::vec3(0.0f, 0.0f, -0.01f),
        glm::vec3(9.2f, 2.35f, 0.08f));
    boardFrame.setMaterial(createMaterial(glm::vec3(0.7f, 0.7f, 0.7f), 0.5f, 0.4f));
    boards.push_back(boardFrame);

    // Viền phấn
    GameObject chalkTray("Chalk Tray",
        position + glm::vec3(0.0f, -1.2f, 0.01f),
        glm::vec3(9.0f, 0.05f, 0.1f));
    chalkTray.setMaterial(createMaterial(glm::vec3(0.6f, 0.6f, 0.6f), 0.4f, 0.5f));
    boards.push_back(chalkTray);
}

// Tạo tủ điện với cửa có thể mở/đóng
void createControlPanel(glm::vec3 position, std::vector<GameObject>& panels) {
    // KÍCH THƯỚC: (chiều sâu, chiều cao, chiều rộng) = (0.15, 0.6, 0.5)
    const float PANEL_DEPTH = 0.15f;    // Độ sâu của tủ (từ tường ra)
    const float PANEL_HEIGHT = 0.6f;    // Chiều cao tủ
    const float PANEL_WIDTH = 0.5f;     // Chiều rộng tủ (song song tường)

    std::cout << "=== TẠO TỦ ĐIỆN (CẤU TRÚC THỰC TẾ) ===" << std::endl;
    std::cout << "Vị trí: (" << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;
    std::cout << "Kích thước tủ: " << PANEL_DEPTH << "m x " << PANEL_HEIGHT << "m x " << PANEL_WIDTH << "m" << std::endl;
    std::cout << "Góc cửa: " << panelDoorAngle << " độ" << std::endl;

    // TỦ ĐIỆN GẮN VÀO TƯỜNG PHẢI (X dương)
    bool isRightWall = (position.x > 0);

    // 1. THÂN TỦ ĐIỆN - KHUNG CHÍNH
    // Thân tủ lõm vào trong tường một chút
    GameObject panelBody("Panel Body",
        position + glm::vec3(-0.02f, 0.0f, 0.0f), // Lùi vào tường 2cm
        glm::vec3(PANEL_DEPTH * 0.9f, PANEL_HEIGHT * 0.95f, PANEL_WIDTH * 0.96f));
    panelBody.setMaterial(createMaterial(glm::vec3(0.12f, 0.12f, 0.15f), 0.8f, 0.5f));
    panels.push_back(panelBody);

    // 2. MẶT SAU TỦ (sát tường)
    GameObject panelBack("Panel Back",
        position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.005f, 0.0f, 0.0f),
        glm::vec3(0.01f, PANEL_HEIGHT * 0.94f, PANEL_WIDTH * 0.94f));
    panelBack.setMaterial(createMaterial(glm::vec3(0.08f, 0.08f, 0.1f), 0.7f, 0.6f));
    panels.push_back(panelBack);

    // 3. CỬA TỦ - MẶT PHẲNG MỎNG (chiều cao, gắn bản lề bên TRÁI)
    // Cửa là một tấm phẳng mỏng, chiều cao bằng tủ, chiều rộng bằng nửa tủ
    float doorWidth = PANEL_WIDTH * 0.48f; // Cửa rộng ~1/2 tủ
    float doorThickness = 0.02f; // Cửa dày 2cm

    // Vị trí bản lề: mép TRÁI của tủ (khi nhìn từ trong phòng)
    float hingePosition = -PANEL_WIDTH / 2.0f + doorWidth / 2.0f + 0.01f;

    // TÍNH TOÁN VỊ TRÍ CỬA KHI MỞ:
    // Khi cửa đóng (0 độ): cửa nằm phía trước thân tủ
    // Khi cửa mở: xoay quanh trục bên trái
    glm::vec3 doorPosition = position + glm::vec3(PANEL_DEPTH / 2.0f - doorThickness / 2.0f,
        0.0f,
        hingePosition);

    GameObject panelDoor("Panel Door",
        doorPosition,
        glm::vec3(doorThickness, PANEL_HEIGHT * 0.94f, doorWidth),
        glm::vec3(0.0f, panelDoorAngle, 0.0f)); // Xoay quanh trục Y

    panelDoor.setMaterial(createMaterial(glm::vec3(0.2f, 0.2f, 0.25f), 0.6f, 0.5f));
    panels.push_back(panelDoor);

    // 4. TAY NẮM CỬA (ở bên PHẢI cửa, cách mép 5cm)
    GameObject doorHandle("Door Handle",
        position + glm::vec3(PANEL_DEPTH / 2.0f, 0.0f, hingePosition + doorWidth / 2.0f - 0.05f),
        glm::vec3(doorThickness * 2.0f, 0.03f, 0.08f),
        glm::vec3(0.0f, panelDoorAngle, 0.0f));
    doorHandle.setMaterial(createMaterial(glm::vec3(0.9f, 0.8f, 0.5f), 0.9f, 0.3f));
    panels.push_back(doorHandle);

    // 5. BẢN LỀ CỬA (3 bản lề)
    for (int i = 0; i < 3; i++) {
        float yPos = -0.2f + i * 0.2f; // Phân bố đều chiều cao

        GameObject doorHinge("Door Hinge " + std::to_string(i),
            position + glm::vec3(PANEL_DEPTH / 2.0f - 0.01f, yPos, hingePosition - doorWidth / 2.0f),
            glm::vec3(0.03f, 0.02f, 0.02f),
            glm::vec3(0.0f, panelDoorAngle, 0.0f));
        doorHinge.setMaterial(createMaterial(glm::vec3(0.7f, 0.7f, 0.7f), 0.8f, 0.4f));
        panels.push_back(doorHinge);
    }

    // 6. BẢNG ĐIỀU KHIỂN BÊN TRONG (MẶT PHẲNG SÁT TƯỜNG)
    // Bảng điều khiển là một mặt phẳng gắn vào mặt sau của tủ
    GameObject controlBoard("Control Board",
        position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.015f, 0.0f, 0.0f), // Sát tường
        glm::vec3(0.01f, PANEL_HEIGHT * 0.88f, PANEL_WIDTH * 0.88f)); // Nhỏ hơn thân tủ

    // Màu bảng điều khiển (xám đen)
    controlBoard.setMaterial(createMaterial(glm::vec3(0.1f, 0.1f, 0.12f), 0.3f, 0.8f));
    panels.push_back(controlBoard);

    // 7. CÁC CÔNG TẮC ĐÈN (9 công tắc) - TRÊN BẢNG ĐIỀU KHIỂN
    // Bố trí 3 hàng x 3 cột
    int switchRows = 3;
    int switchCols = 3;

    // Kích thước mỗi ô công tắc
    float cellWidth = (PANEL_WIDTH * 0.8f) / switchCols;
    float cellHeight = (PANEL_HEIGHT * 0.8f) / switchRows;

    // Vị trí bắt đầu (góc trên bên trái)
    float startX = -cellWidth * (switchCols - 1) / 2.0f;
    float startY = cellHeight * (switchRows - 1) / 2.0f;

    for (int row = 0; row < switchRows; row++) {
        for (int col = 0; col < switchCols; col++) {
            int switchIndex = row * switchCols + col;

            // Tọa độ trong hệ local của tủ
            float localX = startX + col * cellWidth;
            float localY = startY - row * cellHeight;

            // 7.1. NỀN CÔNG TẮC
            GameObject switchBase("Switch Base " + std::to_string(switchIndex),
                position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.02f, localY, localX),
                glm::vec3(0.015f, cellHeight * 0.6f, cellWidth * 0.6f));

            // Màu nền công tắc
            glm::vec3 baseColor = lightsOn[switchIndex] ?
                glm::vec3(0.3f, 0.3f, 0.2f) : glm::vec3(0.15f, 0.15f, 0.15f);
            switchBase.setMaterial(createMaterial(baseColor, 0.4f, 0.6f));
            panels.push_back(switchBase);

            // 7.2. NÚT CÔNG TẮC (có thể nhấn)
            GameObject switchButton("Switch Button " + std::to_string(switchIndex),
                position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.03f, localY, localX),
                glm::vec3(0.02f, cellHeight * 0.4f, cellWidth * 0.4f));

            // Màu nút công tắc
            glm::vec3 buttonColor = lightsOn[switchIndex] ?
                glm::vec3(0.9f, 0.9f, 0.3f) : glm::vec3(0.4f, 0.4f, 0.4f);
            switchButton.setMaterial(createMaterial(buttonColor, 0.2f, 0.5f));
            panels.push_back(switchButton);

            // 7.3. ĐÈN LED CHỈ BÁO (trên nút công tắc)
            GameObject switchLED("Switch LED " + std::to_string(switchIndex),
                position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.035f, localY + cellHeight * 0.15f, localX),
                glm::vec3(0.005f, 0.005f, 0.005f));

            // Đèn LED phát sáng khi bật
            glm::vec3 ledEmissive = lightsOn[switchIndex] ?
                glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(0.1f, 0.1f, 0.1f);

            switchLED.setMaterial(createMaterial(
                glm::vec3(0.05f, 0.05f, 0.05f),
                0.0f, 0.2f,
                ledEmissive,
                lightsOn[switchIndex] ? 2.5f : 0.2f
            ));
            panels.push_back(switchLED);

            // 7.4. NHÃN SỐ (dưới nút công tắc)
            GameObject switchLabel("Switch Label " + std::to_string(switchIndex),
                position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.025f, localY - cellHeight * 0.2f, localX),
                glm::vec3(0.002f, 0.01f, 0.02f));
            switchLabel.setMaterial(createMaterial(glm::vec3(0.8f, 0.8f, 0.8f), 0.0f, 0.3f));
            panels.push_back(switchLabel);
        }
    }

    // 8. CÔNG TẮC QUẠT (6 công tắc) - HÀNG DƯỚI CÙNG
    float fanRowY = -PANEL_HEIGHT * 0.3f;
    float fanSpacing = PANEL_WIDTH * 0.7f / 6.0f;

    for (int i = 0; i < 6; i++) {
        float localX = -PANEL_WIDTH * 0.3f + i * fanSpacing;

        // Nền công tắc quạt
        GameObject fanSwitchBase("Fan Switch Base " + std::to_string(i),
            position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.02f, fanRowY, localX),
            glm::vec3(0.015f, 0.04f, 0.03f));

        glm::vec3 fanBaseColor = fansOn[i] ?
            glm::vec3(0.25f, 0.2f, 0.1f) : glm::vec3(0.15f, 0.15f, 0.15f);
        fanSwitchBase.setMaterial(createMaterial(fanBaseColor, 0.4f, 0.6f));
        panels.push_back(fanSwitchBase);

        // Nút công tắc quạt
        GameObject fanSwitchButton("Fan Switch Button " + std::to_string(i),
            position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.03f, fanRowY, localX),
            glm::vec3(0.02f, 0.03f, 0.02f));

        glm::vec3 fanButtonColor = fansOn[i] ?
            glm::vec3(0.9f, 0.6f, 0.2f) : glm::vec3(0.4f, 0.4f, 0.4f);
        fanSwitchButton.setMaterial(createMaterial(fanButtonColor, 0.2f, 0.5f));
        panels.push_back(fanSwitchButton);
    }

    // 9. CÔNG TẮC ĐIỀU HÒA (3 công tắc) - GÓC DƯỚI BÊN PHẢI
    float acRowY = -PANEL_HEIGHT * 0.35f;
    float acStartX = PANEL_WIDTH * 0.15f;

    for (int i = 0; i < 3; i++) {
        float localX = acStartX + i * PANEL_WIDTH * 0.15f;

        // Nền công tắc điều hòa
        GameObject acSwitchBase("AC Switch Base " + std::to_string(i),
            position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.02f, acRowY, localX),
            glm::vec3(0.015f, 0.04f, 0.04f));

        glm::vec3 acBaseColor = airconOn[i] ?
            glm::vec3(0.1f, 0.2f, 0.25f) : glm::vec3(0.15f, 0.15f, 0.15f);
        acSwitchBase.setMaterial(createMaterial(acBaseColor, 0.4f, 0.6f));
        panels.push_back(acSwitchBase);

        // Nút công tắc điều hòa
        GameObject acSwitchButton("AC Switch Button " + std::to_string(i),
            position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.03f, acRowY, localX),
            glm::vec3(0.02f, 0.03f, 0.03f));

        glm::vec3 acButtonColor = airconOn[i] ?
            glm::vec3(0.2f, 0.7f, 0.9f) : glm::vec3(0.4f, 0.4f, 0.4f);
        acSwitchButton.setMaterial(createMaterial(acButtonColor, 0.2f, 0.5f));
        panels.push_back(acSwitchButton);
    }

    // 10. CẦU DAO TỔNG - GÓC TRÊN BÊN PHẢI
    GameObject mainBreaker("Main Breaker",
        position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.025f, PANEL_HEIGHT * 0.35f, PANEL_WIDTH * 0.3f),
        glm::vec3(0.02f, 0.06f, 0.04f));
    mainBreaker.setMaterial(createMaterial(glm::vec3(0.8f, 0.1f, 0.1f), 0.5f, 0.4f));
    panels.push_back(mainBreaker);

    // 11. ĐÈN BÁO NGUỒN - BÊN CẠNH CẦU DAO
    GameObject powerIndicator("Power Indicator",
        position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.03f, PANEL_HEIGHT * 0.35f, PANEL_WIDTH * 0.15f),
        glm::vec3(0.008f, 0.008f, 0.008f));
    powerIndicator.setMaterial(createMaterial(
        glm::vec3(0.1f, 0.1f, 0.1f),
        0.0f, 0.2f,
        glm::vec3(1.0f, 0.0f, 0.0f), // Đỏ
        2.0f // Luôn sáng
    ));
    panels.push_back(powerIndicator);

    // 12. NHÃN "TỦ ĐIỆN" - PHÍA TRÊN CÙNG
    GameObject panelLabel("Panel Label",
        position + glm::vec3(-PANEL_DEPTH / 2.0f + 0.02f, PANEL_HEIGHT * 0.42f, 0.0f),
        glm::vec3(0.005f, 0.025f, 0.15f));
    panelLabel.setMaterial(createMaterial(glm::vec3(0.9f, 0.9f, 0.9f), 0.1f, 0.6f));
    panels.push_back(panelLabel);

    // 13. VIỀN TỦ - TẠO CHIỀU SÂU
    // Viền xung quanh tủ
    GameObject panelFrame("Panel Frame",
        position,
        glm::vec3(PANEL_DEPTH, PANEL_HEIGHT, PANEL_WIDTH));
    panelFrame.setMaterial(createMaterial(glm::vec3(0.05f, 0.05f, 0.07f), 0.9f, 0.3f));
    panels.push_back(panelFrame);

    std::cout << "✓ Đã tạo tủ điện với " << panels.size() << " thành phần" << std::endl;
    std::cout << "  - Cửa: mặt phẳng mỏng " << doorThickness << "m" << std::endl;
    std::cout << "  - Công tắc: bố trí trên bảng điều khiển sát tường" << std::endl;
    std::cout << "  - Hướng mở: vào trong phòng (góc " << panelDoorAngle << "°)" << std::endl;
    std::cout << "================================" << std::endl;
}

// Tạo máy chiếu
void createProjector(glm::vec3 position, std::vector<GameObject>& projectors) {
    bool isOn = projectorOn;

    // Thanh treo
    GameObject projectorHanger("Projector Hanger",
        position + glm::vec3(0.0f, 0.6f, 0.0f),
        glm::vec3(0.08f, 1.2f, 0.08f));
    projectorHanger.setMaterial(createMaterial(glm::vec3(0.4f, 0.4f, 0.4f), 0.8f, 0.3f));
    projectors.push_back(projectorHanger);

    // Thân máy chiếu
    GameObject projectorBody("Projector Body",
        position,
        glm::vec3(0.4f, 0.15f, 0.3f),
        glm::vec3(0.0f, projectorRotation, projectorAngle));
    projectorBody.setMaterial(createMaterial(glm::vec3(0.2f, 0.2f, 0.2f), 0.8f, 0.4f));
    projectors.push_back(projectorBody);

    // Ống kính
    GameObject projectorLens("Projector Lens",
        position + glm::vec3(0.0f, 0.0f, -0.15f),
        glm::vec3(0.15f, 0.15f, 0.2f),
        glm::vec3(0.0f, projectorRotation, projectorAngle));
    projectorLens.setMaterial(createMaterial(glm::vec3(0.1f, 0.1f, 0.1f), 0.9f, 0.2f));
    projectors.push_back(projectorLens);

    // Đèn chiếu
    GameObject projectorLight("Projector Light",
        position + glm::vec3(0.0f, 0.0f, -0.25f),
        glm::vec3(0.1f, 0.1f, 0.3f),
        glm::vec3(0.0f, projectorRotation, projectorAngle));
    projectorLight.setMaterial(createMaterial(
        glm::vec3(1.0f, 1.0f, 0.9f),
        0.0f, 0.2f,
        isOn ? glm::vec3(1.0f, 1.0f, 0.8f) : glm::vec3(0.0f),
        isOn ? 5.0f : 0.0f));
    projectors.push_back(projectorLight);
}





// ==================== HÀM MAIN ====================
int main() {
    // Khởi tạo GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    // Tạo cửa sổ
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
        "University Classroom Simulation - PBR", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Khởi tạo GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_FRAMEBUFFER_SRGB);

    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    // Compile shaders
    unsigned int pbrShader = compileShader(vertexShaderSource, fragmentShaderSource);
    unsigned int depthShader = compileShader(depthVertexShaderSource, depthFragmentShaderSource);

    if (pbrShader == 0 || depthShader == 0) {
        std::cerr << "Failed to compile shaders" << std::endl;
        return -1;
    }

    // Tạo VAO
    unsigned int cubeVAO = createCubeVAO();
    unsigned int planeVAO = createPlaneVAO();

    // Tạo Shadow Map
    ShadowMap shadowMap(2048, 2048);

    // ==================== TẠO ĐỐI TƯỢNG ====================
    
    std::vector<GameObject> roomObjects;
    std::vector<GameObject> furniture;
    std::vector<GameObject> lights;
    std::vector<GameObject> windows;
    std::vector<GameObject> curtains;
    std::vector<GameObject> doors;
    std::vector<GameObject> fans;
    std::vector<GameObject> aircons;
    std::vector<GameObject> projectors;
    std::vector<GameObject> screens;
    std::vector<GameObject> boards;
    std::vector<GameObject> panels;
    std::vector<GameObject> podiums;

    std::vector<glm::vec3> lightPositions;
    std::vector<glm::vec3> lightColors;


    GameObject greenGround("Green Ground",
        glm::vec3(0.0f, -0.001f, 0.0f), // Đặt sâu dưới phòng
        glm::vec3(100.0f, 0.1f, 100.0f)); // Rất rộng
    greenGround.setMaterial(createMaterial(
        glm::vec3(0.3f, 0.8f, 0.4f), // Xanh lá tươi sáng
        0.0f,
        0.9f,
        glm::vec3(0.0f),
        0.0f
    ));
    roomObjects.push_back(greenGround);
    // 1. PHÒNG VÀ SÀN
    // Sàn
    GameObject floor("Floor",
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(ROOM_WIDTH, 0.1f, ROOM_LENGTH));
    floor.setMaterial(createMaterial(glm::vec3(0.65f, 0.55f, 0.45f), 0.0f, 0.7f));
    roomObjects.push_back(floor);

    // Trần
    GameObject ceiling("Ceiling",
        glm::vec3(0.0f, ROOM_HEIGHT, 0.0f),
        glm::vec3(ROOM_WIDTH, 0.1f, ROOM_LENGTH));
    ceiling.setMaterial(createMaterial(glm::vec3(0.98f, 0.98f, 0.98f), 0.0f, 0.9f));
    roomObjects.push_back(ceiling);

    // Tường phía sau
    GameObject backWall("Back Wall",
        glm::vec3(0.0f, ROOM_HEIGHT / 2, -ROOM_LENGTH / 2),
        glm::vec3(ROOM_WIDTH, ROOM_HEIGHT, 0.1f));
    backWall.setMaterial(createMaterial(glm::vec3(0.96f, 0.96f, 0.95f), 0.0f, 0.7f));
    roomObjects.push_back(backWall);

    // Tường phía trước
    GameObject frontWall("Front Wall",
        glm::vec3(0.0f, ROOM_HEIGHT / 2, ROOM_LENGTH / 2),
        glm::vec3(ROOM_WIDTH, ROOM_HEIGHT, 0.1f));
    frontWall.setMaterial(createMaterial(glm::vec3(0.96f, 0.96f, 0.95f), 0.0f, 0.7f));
    roomObjects.push_back(frontWall);

    // Tường bên trái
    GameObject leftWall("Left Wall",
        glm::vec3(-ROOM_WIDTH / 2, ROOM_HEIGHT / 2, 0.0f),
        glm::vec3(0.1f, ROOM_HEIGHT, ROOM_LENGTH));
    leftWall.setMaterial(createMaterial(glm::vec3(0.96f, 0.96f, 0.95f), 0.0f, 0.7f));
    roomObjects.push_back(leftWall);

    // Tường bên phải
    GameObject rightWall("Right Wall",
        glm::vec3(ROOM_WIDTH / 2, ROOM_HEIGHT / 2, 0.0f),
        glm::vec3(0.1f, ROOM_HEIGHT, ROOM_LENGTH));
    rightWall.setMaterial(createMaterial(glm::vec3(0.96f, 0.96f, 0.95f), 0.0f, 0.7f));
    roomObjects.push_back(rightWall);

    // 2. BẢNG ĐEN
    createBlackboard(glm::vec3(0.0f, 2.2f, -ROOM_LENGTH / 2 + 0.051f), boards);

    // 3. MÀN CHIẾU
    createProjectorScreen(glm::vec3(0.0f, 3.5f, -ROOM_LENGTH / 2 + 0.1f), screens);

    // 4. BỤC GIẢNG
    createPodium(glm::vec3(-ROOM_WIDTH / 2 + 5.625f, 0.175f, -ROOM_LENGTH / 2 + 0.5f), podiums);

    // 5. BÀN GIÁO VIÊN
    float teacherDeskX = -7.0f; 
    float teacherDeskZ = -ROOM_LENGTH / 2 + 2.0f; // Dịch ra xa bảng hơn


    // Bàn giáo viên (cao hơn 0.35m để trên bục)
    createTeacherDesk(glm::vec3(teacherDeskX, 0.35f + 0.175f, teacherDeskZ), furniture);

    // Ghế giáo viên (cũng cao hơn)
    createTeacherChair(glm::vec3(teacherDeskX, 0.35f + 0.175f, teacherDeskZ - 0.7f), furniture);
    // 6. CỬA SỔ
    float windowSpacing = ROOM_LENGTH / 4.0f;
    for (int i = 0; i < 3; i++) {
        float zPos = -ROOM_LENGTH / 2 + (i + 1) * windowSpacing;
        createThreePanelWindow(glm::vec3(-ROOM_WIDTH / 2 + 0.06f, ROOM_HEIGHT / 2 - 0.5f, zPos),
            windows, i);
    }

    // 7. RÈM CỬA
    for (int i = 0; i < 3; i++) {
        float zPos = -ROOM_LENGTH / 2 + (i + 1) * windowSpacing;
        createRollerCurtain(glm::vec3(-ROOM_WIDTH / 2 + 0.2f, ROOM_HEIGHT - 0.5f, zPos),
            curtains, i);
    }

    // 8. ĐIỀU HÒA
    for (int i = 0; i < 3; i++) {
        float zPos = -ROOM_LENGTH / 2 + (i + 1) * windowSpacing;
        createHorizontalAircon(glm::vec3(-ROOM_WIDTH / 2 + 0.15f, ROOM_HEIGHT - 0.3f, zPos),
            aircons, i);
    }

    // 9. CỬA RA VÀO
    float doorSpacing = ROOM_LENGTH / 2.0f * 3.0f; // Cách nhau 3/5 chiều dài phòng

    // Cửa 1: vị trí Z = -ROOM_LENGTH/2 + 2/5 * ROOM_LENGTH (cách đầu phòng 2/5)
    float door1Z = -ROOM_LENGTH / 2 + (ROOM_LENGTH * 2.0f / 11.0f);
    createDoubleDoor(glm::vec3(ROOM_WIDTH / 2 - 0.05f, ROOM_HEIGHT / 2 - 2.0f, door1Z),
        doors, 0);

    // Cửa 2: vị trí Z = -ROOM_LENGTH/2 + 3/5 * ROOM_LENGTH (cách cửa 1 khoảng 3/5 chiều dài)
    float door2Z = -ROOM_LENGTH / 2 + (ROOM_LENGTH * 3.0f / 3.5f);
    createDoubleDoor(glm::vec3(ROOM_WIDTH / 2 - 0.05f, ROOM_HEIGHT / 2 - 2.0f, door2Z),
        doors, 1);

    // 10. ĐÈN LED
    int lightIndex = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float x = -5.0f + i * 5.0f;
            float z = -7.0f + j * 7.0f;

            createLEDLight(glm::vec3(x, ROOM_HEIGHT - 0.1f, z), lights, lightIndex);

            lightPositions.push_back(glm::vec3(x, ROOM_HEIGHT - 0.15f, z));
            lightColors.push_back(lightsOn[lightIndex] ? glm::vec3(300.0f, 300.0f, 280.0f) * lightIntensity : glm::vec3(0.0f));

            lightIndex++;
        }
    }

    // 11. QUẠT TRẦN - 3 hàng × 2 cột = 6 quạt
    std::vector<glm::vec3> fanPositions;
    for (int row = 0; row < 3; row++) {        // 3 HÀNG
        for (int col = 0; col < 2; col++) {    // 2 CỘT
            // Tính toán vị trí cân đối
            float x = -ROOM_WIDTH / 2 + 4.0f + col * 8.0f;  // 2 cột cách đều
            float z = -ROOM_LENGTH / 2 + 5.0f + row * 7.0f; // 3 hàng cách đều

            fanPositions.push_back(glm::vec3(x, ROOM_HEIGHT - 0.4f, z));
            std::cout << "Quạt " << (row * 2 + col) << ": x=" << x << ", z=" << z << std::endl;
        }
    }
    for (int i = 0; i < 6; i++) {
        createCeilingFan(fanPositions[i], fans, i);
    }

    // 12. BÀN GHẾ HỌC SINH - 4 hàng, mỗi hàng 8 bộ
    float deskWidth = 0.6f;
    float rowPositions[4];
    rowPositions[0] = -ROOM_WIDTH / 2 + 2.5f;           // Hàng 1: gần tường trái
    rowPositions[1] = rowPositions[0] + 3.22f;        // Hàng 2: cách hàng 1: 2.5m
    rowPositions[2] = rowPositions[1] + 4.76f;        // Hàng 3: cách hàng 2: 2.5m
    rowPositions[3] = ROOM_WIDTH / 2 - 2.0f - deskWidth / 2; // Hàng 4: gần tường phải

    int deskCount = 0;
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {  // 8 bộ mỗi hàng
            float x = rowPositions[row];
            float z = -ROOM_LENGTH / 2 + 5.0f + col * 1.8f;  // Tăng khoảng cách giữa các dãy

            createStudentDeskChair(glm::vec3(x, 0.0f, z), furniture, deskCount);
            deskCount++;
        }
    }

    // 13. MÁY CHIẾU
    createProjector(glm::vec3(0.0f, ROOM_HEIGHT - 0.5f, -ROOM_LENGTH / 2 + 4.0f), projectors);

    // 14. TỦ CÔNG TẮC - GẦN BẢNG HƠN, CAO VỪA TẦM MẮT
    float panelX = ROOM_WIDTH / 2 - PANEL_DEPTH / 2.0f;  // Sát tường phải
    float panelY = 1.6f;                            // Cao 1.6m (tầm mắt người lớn)
    float panelZ = -ROOM_LENGTH / 2 + 1.5f;           // Cách bảng 1.5m

    std::cout << "\n⚡ THIẾT LẬP TỦ ĐIỆN ⚡" << std::endl;
    std::cout << "Vị trí: Tường phải, gần bảng" << std::endl;
    std::cout << "Tọa độ: X=" << panelX << "m, Y=" << panelY << "m, Z=" << panelZ << "m" << std::endl;
    std::cout << "Kích thước: " << PANEL_DEPTH << "m (sâu) x "
        << PANEL_HEIGHT << "m (cao) x " << PANEL_WIDTH << "m (rộng)" << std::endl;
    std::cout << "Khoảng cách tới bảng: " << abs(panelZ - (-ROOM_LENGTH / 2)) << "m" << std::endl;

    createControlPanel(glm::vec3(panelX, panelY, panelZ), panels);

    // Kiểm tra số lượng đối tượng
    std::cout << "Room objects: " << roomObjects.size() << std::endl;
    std::cout << "Furniture: " << furniture.size() << std::endl;
    std::cout << "Lights: " << lights.size() << std::endl;
    std::cout << "Total objects: " << roomObjects.size() + furniture.size() + lights.size() +
        windows.size() + curtains.size() + doors.size() + fans.size() + aircons.size() +
        projectors.size() + screens.size() + boards.size() + panels.size() + podiums.size() << std::endl;

    // ==================== VÒNG LẶP CHÍNH ====================
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        // Kiểm tra và cập nhật tủ điện khi trạng thái thay đổi
        static bool panelStatesChanged = false;
        static bool lastPanelLights[9] = { false };
        static bool lastPanelFans[6] = { false };
        static bool lastPanelAC[3] = { false };

        // So sánh trạng thái hiện tại với lần trước
        for (int i = 0; i < 9; i++) {
            if (lastPanelLights[i] != lightsOn[i]) {
                panelStatesChanged = true;
                break;
            }
        }
        for (int i = 0; i < 6; i++) {
            if (lastPanelFans[i] != fansOn[i]) {
                panelStatesChanged = true;
                break;
            }
        }
        for (int i = 0; i < 3; i++) {
            if (lastPanelAC[i] != airconOn[i]) {
                panelStatesChanged = true;
                break;
            }
        }

        // Nếu có thay đổi, cập nhật tủ điện
        if (panelStatesChanged) {
            // Lưu trạng thái mới
            for (int i = 0; i < 9; i++) lastPanelLights[i] = lightsOn[i];
            for (int i = 0; i < 6; i++) lastPanelFans[i] = fansOn[i];
            for (int i = 0; i < 3; i++) lastPanelAC[i] = airconOn[i];

            // Tạo lại tủ điện
            panels.clear();

            float panelX = ROOM_WIDTH / 2 - PANEL_DEPTH / 2.0f;
            float panelY = 1.6f;
            float panelZ = -ROOM_LENGTH / 2 + 1.5f;

            createControlPanel(glm::vec3(panelX, panelY, panelZ), panels);

            panelStatesChanged = false;
            std::cout << "🔄 Đã cập nhật tủ điện với trạng thái mới" << std::endl;
        }

        // Trong phần vẽ đối tượng, cập nhật cửa tủ
        for (auto& panel : panels) {
            // Cập nhật góc xoay cho cửa và các phần liên quan
            if (panel.name.find("Panel Door") != std::string::npos ||
                panel.name.find("Door Handle") != std::string::npos ||
                panel.name.find("Door Hinge") != std::string::npos) {

                // Cửa xoay quanh trục Y, mở vào trong phòng
                panel.rotation.y = panelDoorAngle;
                panel.updateModelMatrix();
            }

            drawCube(pbrShader, cubeVAO, panel);
        }

        for (int i = 0; i < 3; i++) {
            if (windowMoving[i]) {
                // Interpolate mượt từ vị trí hiện tại đến mục tiêu
                float speed = 2.0f * deltaTime; // Tốc độ trượt
                float diff = windowSlideTarget[i] - windowSlideCurrent[i];

                if (fabs(diff) < 0.001f) {
                    windowSlideCurrent[i] = windowSlideTarget[i];
                    windowMoving[i] = false;
                }
                else {
                    windowSlideCurrent[i] += (diff > 0 ? speed : -speed);
                    windowSlideCurrent[i] = clamp(windowSlideCurrent[i], 0.0f, 1.0f);
                }

                // Tạo lại cửa sổ với vị trí mới
                windows.clear();
                for (int j = 0; j < 3; j++) {
                    float zPos = -ROOM_LENGTH / 2 + (j + 1) * windowSpacing;
                    createThreePanelWindow(glm::vec3(-ROOM_WIDTH / 2 + 0.06f, ROOM_HEIGHT / 2 - 0.5f, zPos),
                        windows, j);
                }
            }
        }
        // Cập nhật animation
        for (int i = 0; i < 6; i++) {
            if (fansOn[i]) {
                fanRotation[i] += deltaTime * 120.0f;
                if (fanRotation[i] >= 360.0f) fanRotation[i] -= 360.0f;
            }
        }

        // Cập nhật điều hòa
        for (int i = 0; i < 3; i++) {
            if (airconOn[i]) {
                airconLouverAngle[i] = sin(currentFrame * 2.0f + static_cast<float>(i)) * 30.0f;
            }
            else {
                airconLouverAngle[i] = 0.0f;
            }
        }

        // Cập nhật máy chiếu
        if (projectorOn) {
            projectorRotation = sin(currentFrame * 0.5f) * 5.0f;
        }
        else {
            projectorRotation = 0.0f;
        }

        // Cập nhật đèn
        for (int i = 0; i < 9; i++) {
            float intensity = lightsOn[i] ? lightIntensity : 0.0f;
            lightColors[i] = glm::vec3(300.0f, 300.0f, 280.0f) * intensity;
        }

        // Cập nhật màn chiếu
        if (screenIsLowering) {
            // Hạ màn chiếu xuống
            projectorScreenHeight = clamp(projectorScreenHeight + deltaTime * 0.8f, 0.0f, 1.0f);
            // Dừng khi đã hạ xong
            if (projectorScreenHeight >= 1.0f) {
                screenIsLowering = false;
            }
        }
        else if (screenIsRaising) {
            // Thu màn chiếu lên
            projectorScreenHeight = clamp(projectorScreenHeight - deltaTime * 0.8f, 0.0f, 1.0f);
            // Dừng khi đã thu xong
            if (projectorScreenHeight <= 0.0f) {
                screenIsRaising = false;
            }
        }
        screens.clear();  // Xóa màn chiếu cũ
        createProjectorScreen(glm::vec3(0.0f, 3.5f, -ROOM_LENGTH / 2 + 0.1f), screens);

        if (curtainsNeedUpdate) {  // Thêm biến này
            // Xóa danh sách rèm cũ
            curtains.clear();

            // Tạo lại rèm với vị trí mới
            for (int i = 0; i < 3; i++) {
                float zPos = -ROOM_LENGTH / 2 + (i + 1) * windowSpacing;
                createRollerCurtain(glm::vec3(-ROOM_WIDTH / 2 + 0.2f, ROOM_HEIGHT - 0.5f, zPos),
                    curtains, i);
            }

            curtainsNeedUpdate = false;
        }
        // 1. RENDER SHADOW MAP
        shadowMap.bindForWriting();

        glm::mat4 lightProjection = glm::ortho(-15.0f, 15.0f, -10.0f, 10.0f, 2.0f, 25.0f);
        glm::mat4 lightView = glm::lookAt(glm::vec3(0.0f, 12.0f, 0.0f),
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 0.0f, 1.0f));
        glm::mat4 lightSpaceMatrix = lightProjection * lightView;

        glUseProgram(depthShader);
        glUniformMatrix4fv(glGetUniformLocation(depthShader, "lightSpaceMatrix"), 1,
            GL_FALSE, glm::value_ptr(lightSpaceMatrix));

        glBindVertexArray(cubeVAO);

        // Hàm vẽ các đối tượng vào shadow map
        auto drawObjectsToShadowMap = [&](std::vector<GameObject>& objects) {
            for (auto& obj : objects) {
                if (!obj.isActive) continue;

                glUniformMatrix4fv(glGetUniformLocation(depthShader, "model"), 1,
                    GL_FALSE, glm::value_ptr(obj.model));
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
            };

        drawObjectsToShadowMap(roomObjects);
        drawObjectsToShadowMap(furniture);
        drawObjectsToShadowMap(windows);
        drawObjectsToShadowMap(doors);
        drawObjectsToShadowMap(fans);
        drawObjectsToShadowMap(aircons);
        drawObjectsToShadowMap(lights);
        drawObjectsToShadowMap(projectors);
        drawObjectsToShadowMap(screens);
        drawObjectsToShadowMap(boards);
        drawObjectsToShadowMap(panels);
        drawObjectsToShadowMap(podiums);
        drawObjectsToShadowMap(curtains);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // 2. RENDER SCENE CHÍNH
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.7f, 0.85f, 1.0f, 1.0f);

        glUseProgram(pbrShader);

        // Ma trận view và projection
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(75.0f),
            static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT),
            0.1f, 100.0f);

        // Truyền uniform
        GLint viewLoc = glGetUniformLocation(pbrShader, "view");
        GLint projLoc = glGetUniformLocation(pbrShader, "projection");
        GLint lightSpaceLoc = glGetUniformLocation(pbrShader, "lightSpaceMatrix");
        GLint viewPosLoc = glGetUniformLocation(pbrShader, "viewPos");

        if (viewLoc != -1) glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        if (projLoc != -1) glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
        if (lightSpaceLoc != -1) glUniformMatrix4fv(lightSpaceLoc, 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
        if (viewPosLoc != -1) glUniform3fv(viewPosLoc, 1, glm::value_ptr(cameraPos));

        // Truyền cường độ ánh sáng
        GLint ambientStrengthLoc = glGetUniformLocation(pbrShader, "ambientStrength");
        if (ambientStrengthLoc != -1) {
            glUniform1f(ambientStrengthLoc, lightIntensity * 0.9f);
        }

        // Truyền đèn
        GLint lightCountLoc = glGetUniformLocation(pbrShader, "lightCount");
        if (lightCountLoc != -1) {
            glUniform1i(lightCountLoc, static_cast<int>(lightPositions.size()));
        }

        for (size_t i = 0; i < lightPositions.size(); ++i) {
            std::string posName = "lightPositions[" + std::to_string(i) + "]";
            std::string colName = "lightColors[" + std::to_string(i) + "]";

            GLint posLoc = glGetUniformLocation(pbrShader, posName.c_str());
            GLint colLoc = glGetUniformLocation(pbrShader, colName.c_str());

            if (posLoc != -1) glUniform3fv(posLoc, 1, glm::value_ptr(lightPositions[i]));
            if (colLoc != -1) glUniform3fv(colLoc, 1, glm::value_ptr(lightColors[i]));
        }

        // Bind shadow map
        shadowMap.bindForReading(GL_TEXTURE0);
        GLint shadowMapLoc = glGetUniformLocation(pbrShader, "shadowMap");
        if (shadowMapLoc != -1) {
            glUniform1i(shadowMapLoc, 0);
        }

        // ==================== VẼ TẤT CẢ ĐỐI TƯỢNG ====================

        auto drawObjects = [&](std::vector<GameObject>& objects) {
            for (auto& obj : objects) {
                drawCube(pbrShader, cubeVAO, obj);
            }
            };

        // Cập nhật và vẽ tất cả đối tượng
        drawObjects(roomObjects);
        drawObjects(podiums);
        drawObjects(boards);
        drawObjects(screens);
        drawObjects(furniture);
        drawObjects(windows);
        drawObjects(curtains);
        drawObjects(doors);
        drawObjects(aircons);
        drawObjects(panels);

        // Cập nhật và vẽ quạt với animation
        for (auto& fan : fans) {
            // Tìm fan index từ tên
            int fanIdx = 0;
            if (fan.name.find("Fan Disc") != std::string::npos) {
                size_t pos = fan.name.find_last_of(" ");
                if (pos != std::string::npos) {
                    fanIdx = std::stoi(fan.name.substr(pos + 1));
                }
            }
            else if (fan.name.find("Fan Blade") != std::string::npos) {
                size_t pos = fan.name.find_last_of(" ");
                if (pos != std::string::npos) {
                    int bladeNum = std::stoi(fan.name.substr(pos + 1));
                    fanIdx = bladeNum / 3; // 3 blades per fan
                }
            }
            else if (fan.name.find("Fan Motor") != std::string::npos) {
                size_t pos = fan.name.find_last_of(" ");
                if (pos != std::string::npos) {
                    fanIdx = std::stoi(fan.name.substr(pos + 1));
                }
            }

            // Cập nhật rotation
            if (fan.name.find("Fan Disc") != std::string::npos ||
                fan.name.find("Fan Motor") != std::string::npos) {
                fan.rotation.y = fanRotation[fanIdx];
                fan.updateModelMatrix();
            }
            else if (fan.name.find("Fan Blade") != std::string::npos) {
                size_t pos = fan.name.find_last_of(" ");
                if (pos != std::string::npos) {
                    int bladeNum = std::stoi(fan.name.substr(pos + 1));
                    float baseAngle = static_cast<float>(bladeNum % 3) * 120.0f;
                    fan.rotation.y = baseAngle + fanRotation[fanIdx];
                    fan.updateModelMatrix();
                }
            }
            else if (fan.name.find("Blade Tip") != std::string::npos) {
                size_t pos = fan.name.find_last_of(" ");
                if (pos != std::string::npos) {
                    int bladeNum = std::stoi(fan.name.substr(pos + 1));
                    float baseAngle = static_cast<float>(bladeNum % 3) * 120.0f;
                    fan.rotation.y = baseAngle + fanRotation[fanIdx];
                    fan.updateModelMatrix();
                }
            }

            drawCube(pbrShader, cubeVAO, fan);
        }

        // Cập nhật và vẽ đèn
        for (auto& light : lights) {
            if (light.name.find("LED Light Source") != std::string::npos) {
                size_t pos = light.name.find_last_of(" ");
                if (pos != std::string::npos) {
                    int lightNum = std::stoi(light.name.substr(pos + 1));
                    bool isOn = lightsOn[lightNum % 9];
                    light.material.emissive = isOn ? glm::vec3(1.0f, 1.0f, 0.9f) : glm::vec3(0.0f);
                    light.material.emissiveStrength = isOn ? 4.0f * lightIntensity : 0.0f;
                }
            }
            drawCube(pbrShader, cubeVAO, light);
        }

        // Cập nhật và vẽ máy chiếu
        for (auto& projectorObj : projectors) {
            if (projectorObj.name == "Projector Light") {
                projectorObj.material.emissive = projectorOn ? glm::vec3(1.0f, 1.0f, 0.8f) : glm::vec3(0.0f);
                projectorObj.material.emissiveStrength = projectorOn ? 5.0f : 0.0f;
            }
            if (projectorObj.name == "Projector Body" || projectorObj.name == "Projector Lens" ||
                projectorObj.name == "Projector Light") {
                projectorObj.rotation.y = projectorRotation;
                projectorObj.rotation.z = projectorAngle;
                projectorObj.updateModelMatrix();
            }
            drawCube(pbrShader, cubeVAO, projectorObj);
        }

        // Hiển thị
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Dọn dẹp
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteVertexArrays(1, &planeVAO);
    glDeleteProgram(pbrShader);
    glDeleteProgram(depthShader);

    glfwTerminate();
    return 0;
}