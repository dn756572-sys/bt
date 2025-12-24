#pragma once
#include <glm/glm.hpp>

struct Material {
    glm::vec3 albedo;
    float metallic;
    float roughness;
    float ao;
    glm::vec3 emissive;
    float emissiveStrength;

    Material(glm::vec3 alb = glm::vec3(0.7f),
        float met = 0.2f,
        float rough = 0.5f,
        float ao_val = 1.0f,
        glm::vec3 emis = glm::vec3(0.0f),
        float emisStr = 0.0f)
        : albedo(alb), metallic(met), roughness(rough),
        ao(ao_val), emissive(emis), emissiveStrength(emisStr) {}
};

namespace Materials {
    // Tường và trần
    static Material WhiteWall = Material(
        glm::vec3(0.95f, 0.95f, 0.95f), // Trắng
        0.0f, 0.8f, 1.0f
    );

    // Sàn gạch
    static Material FloorTile = Material(
        glm::vec3(0.3f, 0.3f, 0.4f), // Xám xanh
        0.0f, 0.7f, 1.0f
    );

    // Gỗ
    static Material Wood = Material(
        glm::vec3(0.6f, 0.4f, 0.2f), // Gỗ sồi
        0.1f, 0.6f, 1.0f
    );

    static Material DarkWood = Material(
        glm::vec3(0.4f, 0.3f, 0.2f), // Gỗ tối
        0.1f, 0.7f, 1.0f
    );

    // Kim loại
    static Material Metal = Material(
        glm::vec3(0.7f, 0.7f, 0.7f), // Xám sáng
        0.9f, 0.3f, 1.0f
    );

    static Material Chrome = Material(
        glm::vec3(0.8f, 0.8f, 0.8f), // Chrome
        1.0f, 0.1f, 1.0f
    );

    // Bảng đen
    static Material Blackboard = Material(
        glm::vec3(0.1f, 0.1f, 0.1f), // Đen
        0.0f, 0.9f, 1.0f
    );

    // Kính
    static Material Glass = Material(
        glm::vec3(0.8f, 0.9f, 1.0f), // Xanh nhạt
        0.0f, 0.1f, 1.0f
    );

    // Đèn
    static Material Light = Material(
        glm::vec3(1.0f, 1.0f, 0.9f), // Vàng trắng
        0.0f, 0.5f, 1.0f,
        glm::vec3(1.0f, 1.0f, 0.8f), // Emissive
        5.0f
    );

    // Vải rèm
    static Material Curtain = Material(
        glm::vec3(0.8f, 0.7f, 0.6f), // Màu be
        0.0f, 0.9f, 1.0f
    );

    // Nhựa (ghế)
    static Material Plastic = Material(
        glm::vec3(0.3f, 0.3f, 0.5f), // Xanh xám
        0.0f, 0.8f, 1.0f
    );

    // Màn chiếu
    static Material ProjectorScreen = Material(
        glm::vec3(0.95f, 0.95f, 0.95f), // Trắng
        0.0f, 0.7f, 1.0f
    );

};