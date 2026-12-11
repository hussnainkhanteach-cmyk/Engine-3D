#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace engine {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    Vec3() = default;
    Vec3(float xValue, float yValue, float zValue);

    Vec3 operator+(const Vec3& other) const;
    Vec3 operator-(const Vec3& other) const;
    Vec3 operator*(float scalar) const;
    Vec3 operator/(float scalar) const;
    Vec3& operator+=(const Vec3& other);
    float dot(const Vec3& other) const;
    Vec3 cross(const Vec3& other) const;
    float length() const;
    Vec3 normalized() const;
};

struct Vec4 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;
};

struct Mat4 {
    float m[16]{};

    static Mat4 identity();
    static Mat4 perspective(float verticalFovDegrees, float aspect, float nearPlane, float farPlane);
    static Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up);
    static Mat4 translation(const Vec3& position);
    static Mat4 rotationX(float radians);
    static Mat4 rotationY(float radians);
    static Mat4 scaling(float scale);

    Mat4 operator*(const Mat4& other) const;
    Vec4 operator*(const Vec4& value) const;
};

struct Vertex {
    Vec3 position;
    Vec3 normal;
};

struct Triangle {
    std::uint32_t a = 0;
    std::uint32_t b = 0;
    std::uint32_t c = 0;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<Triangle> triangles;

    static Mesh cube(float size = 1.0f);
    static Mesh plane(float size = 10.0f, int divisions = 10);
};

struct Color {
    std::uint8_t r = 255;
    std::uint8_t g = 255;
    std::uint8_t b = 255;
};

struct Camera {
    Vec3 position{0.0f, 2.0f, 7.0f};
    float yaw = 0.0f;
    float pitch = -0.18f;
    float fovDegrees = 60.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    Mat4 viewMatrix() const;
    Vec3 forward() const;
};

struct Model {
    Mesh mesh;
    Mat4 transform = Mat4::identity();
    Color color{255, 255, 255};
};

struct Scene {
    std::vector<Model> models;
};

class FrameBuffer {
public:
    FrameBuffer(int width, int height);

    int width() const;
    int height() const;
    std::uint32_t* pixels();
    const std::uint32_t* pixels() const;
    void clear(Color color);

private:
    int width_;
    int height_;
    std::vector<std::uint32_t> pixels_;
};

class Renderer {
public:
    void render(const Scene& scene, const Camera& camera, FrameBuffer& target);

private:
    std::vector<float> depth_;
};

Mat4 multiply(const Mat4& left, const Mat4& right);
float radians(float degrees);

} // namespace engine
