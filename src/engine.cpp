#include "engine/engine.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace engine {

namespace {
constexpr float kPi = 3.14159265358979323846f;

std::uint32_t rgb(Color color) {
    return (static_cast<std::uint32_t>(color.r) << 16) |
           (static_cast<std::uint32_t>(color.g) << 8) |
           static_cast<std::uint32_t>(color.b);
}

Color shade(Color color, float amount) {
    amount = std::clamp(amount, 0.12f, 1.0f);
    return {
        static_cast<std::uint8_t>(std::clamp(color.r * amount, 0.0f, 255.0f)),
        static_cast<std::uint8_t>(std::clamp(color.g * amount, 0.0f, 255.0f)),
        static_cast<std::uint8_t>(std::clamp(color.b * amount, 0.0f, 255.0f))
    };
}

Vec3 barycentric(const Vec3& a, const Vec3& b, const Vec3& c, float x, float y) {
    const float denom = (b.y - c.y) * (a.x - c.x) + (c.x - b.x) * (a.y - c.y);
    if (std::fabs(denom) < 0.000001f) {
        return {0.0f, 0.0f, 0.0f};
    }
    const float wA = ((b.y - c.y) * (x - c.x) + (c.x - b.x) * (y - c.y)) / denom;
    const float wB = ((c.y - a.y) * (x - c.x) + (a.x - c.x) * (y - c.y)) / denom;
    return {wA, wB, 1.0f - wA - wB};
}
}

Vec3::Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
Vec3 Vec3::operator+(const Vec3& other) const { return {x + other.x, y + other.y, z + other.z}; }
Vec3 Vec3::operator-(const Vec3& other) const { return {x - other.x, y - other.y, z - other.z}; }
Vec3 Vec3::operator*(float scalar) const { return {x * scalar, y * scalar, z * scalar}; }
Vec3 Vec3::operator/(float scalar) const { return {x / scalar, y / scalar, z / scalar}; }
Vec3& Vec3::operator+=(const Vec3& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}
float Vec3::dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }
Vec3 Vec3::cross(const Vec3& other) const {
    return {y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x};
}
float Vec3::length() const { return std::sqrt(dot(*this)); }
Vec3 Vec3::normalized() const {
    const float len = length();
    return len > 0.000001f ? *this / len : Vec3{};
}

Mat4 Mat4::identity() {
    Mat4 result{};
    result.m[0] = result.m[5] = result.m[10] = result.m[15] = 1.0f;
    return result;
}

Mat4 Mat4::perspective(float verticalFovDegrees, float aspect, float nearPlane, float farPlane) {
    Mat4 result{};
    const float f = 1.0f / std::tan(radians(verticalFovDegrees) * 0.5f);
    result.m[0] = f / aspect;
    result.m[5] = f;
    result.m[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
    result.m[11] = -1.0f;
    result.m[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
    return result;
}

Mat4 Mat4::lookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
    const Vec3 f = (target - eye).normalized();
    const Vec3 s = f.cross(up).normalized();
    const Vec3 u = s.cross(f);
    Mat4 result = Mat4::identity();
    result.m[0] = s.x;
    result.m[4] = s.y;
    result.m[8] = s.z;
    result.m[1] = u.x;
    result.m[5] = u.y;
    result.m[9] = u.z;
    result.m[2] = -f.x;
    result.m[6] = -f.y;
    result.m[10] = -f.z;
    result.m[12] = -s.dot(eye);
    result.m[13] = -u.dot(eye);
    result.m[14] = f.dot(eye);
    return result;
}

Mat4 Mat4::translation(const Vec3& position) {
    Mat4 result = identity();
    result.m[12] = position.x;
    result.m[13] = position.y;
    result.m[14] = position.z;
    return result;
}

Mat4 Mat4::rotationX(float radiansValue) {
    Mat4 result = identity();
    const float c = std::cos(radiansValue);
    const float s = std::sin(radiansValue);
    result.m[5] = c;
    result.m[6] = s;
    result.m[9] = -s;
    result.m[10] = c;
    return result;
}

Mat4 Mat4::rotationY(float radiansValue) {
    Mat4 result = identity();
    const float c = std::cos(radiansValue);
    const float s = std::sin(radiansValue);
    result.m[0] = c;
    result.m[2] = -s;
    result.m[8] = s;
    result.m[10] = c;
    return result;
}

Mat4 Mat4::scaling(float scale) {
    Mat4 result = identity();
    result.m[0] = scale;
    result.m[5] = scale;
    result.m[10] = scale;
    return result;
}

Mat4 Mat4::operator*(const Mat4& other) const { return multiply(*this, other); }

Vec4 Mat4::operator*(const Vec4& value) const {
    return {
        m[0] * value.x + m[4] * value.y + m[8] * value.z + m[12] * value.w,
        m[1] * value.x + m[5] * value.y + m[9] * value.z + m[13] * value.w,
        m[2] * value.x + m[6] * value.y + m[10] * value.z + m[14] * value.w,
        m[3] * value.x + m[7] * value.y + m[11] * value.z + m[15] * value.w
    };
}

Mat4 multiply(const Mat4& left, const Mat4& right) {
    Mat4 result{};
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 4; ++row) {
            result.m[column * 4 + row] =
                left.m[row] * right.m[column * 4] +
                left.m[4 + row] * right.m[column * 4 + 1] +
                left.m[8 + row] * right.m[column * 4 + 2] +
                left.m[12 + row] * right.m[column * 4 + 3];
        }
    }
    return result;
}

float radians(float degrees) { return degrees * kPi / 180.0f; }

Mat4 Camera::viewMatrix() const {
    const Vec3 forwardVector = forward();
    return Mat4::lookAt(position, position + forwardVector, {0.0f, 1.0f, 0.0f});
}

Vec3 Camera::forward() const {
    const Vec3 direction{
        std::sin(yaw) * std::cos(pitch),
        std::sin(pitch),
        -std::cos(yaw) * std::cos(pitch)
    };
    return direction.normalized();
}

Mesh Mesh::cube(float size) {
    const float h = size * 0.5f;
    Mesh mesh;
    mesh.vertices = {
        {{-h,-h,-h},{-1,-1,-1}}, {{ h,-h,-h},{ 1,-1,-1}}, {{ h, h,-h},{ 1, 1,-1}}, {{-h, h,-h},{-1, 1,-1}},
        {{-h,-h, h},{-1,-1, 1}}, {{ h,-h, h},{ 1,-1, 1}}, {{ h, h, h},{ 1, 1, 1}}, {{-h, h, h},{-1, 1, 1}}
    };
    mesh.triangles = {
        {0,2,1},{0,3,2}, {4,5,6},{4,6,7},
        {0,1,5},{0,5,4}, {3,7,6},{3,6,2},
        {0,4,7},{0,7,3}, {1,2,6},{1,6,5}
    };
    for (auto& vertex : mesh.vertices) {
        vertex.normal = vertex.normal.normalized();
    }
    return mesh;
}

Mesh Mesh::plane(float size, int divisions) {
    Mesh mesh;
    divisions = std::max(1, divisions);
    const float step = size / divisions;
    const float half = size * 0.5f;
    for (int z = 0; z <= divisions; ++z) {
        for (int x = 0; x <= divisions; ++x) {
            mesh.vertices.push_back({{-half + x * step, 0.0f, -half + z * step}, {0.0f, 1.0f, 0.0f}});
        }
    }
    const int row = divisions + 1;
    for (int z = 0; z < divisions; ++z) {
        for (int x = 0; x < divisions; ++x) {
            const std::uint32_t i = z * row + x;
            mesh.triangles.push_back({i, i + row + 1, i + 1});
            mesh.triangles.push_back({i, i + row, i + row + 1});
        }
    }
    return mesh;
}

FrameBuffer::FrameBuffer(int width, int height)
    : width_(width), height_(height), pixels_(static_cast<std::size_t>(width * height), 0) {}
int FrameBuffer::width() const { return width_; }
int FrameBuffer::height() const { return height_; }
std::uint32_t* FrameBuffer::pixels() { return pixels_.data(); }
const std::uint32_t* FrameBuffer::pixels() const { return pixels_.data(); }
void FrameBuffer::clear(Color color) {
    std::fill(pixels_.begin(), pixels_.end(), rgb(color));
}

void Renderer::render(const Scene& scene, const Camera& camera, FrameBuffer& target) {
    target.clear({18, 22, 30});
    depth_.assign(static_cast<std::size_t>(target.width() * target.height()),
                  std::numeric_limits<float>::infinity());

    const Mat4 projection = Mat4::perspective(
        camera.fovDegrees,
        static_cast<float>(target.width()) / static_cast<float>(target.height()),
        camera.nearPlane,
        camera.farPlane);
    const Mat4 view = camera.viewMatrix();

    for (const Model& model : scene.models) {
        const Mat4 mvp = projection * (view * model.transform);
        for (const Triangle& triangle : model.mesh.triangles) {
            const Vertex& va = model.mesh.vertices[triangle.a];
            const Vertex& vb = model.mesh.vertices[triangle.b];
            const Vertex& vc = model.mesh.vertices[triangle.c];

            Vec4 ca = mvp * Vec4{va.position.x, va.position.y, va.position.z, 1.0f};
            Vec4 cb = mvp * Vec4{vb.position.x, vb.position.y, vb.position.z, 1.0f};
            Vec4 cc = mvp * Vec4{vc.position.x, vc.position.y, vc.position.z, 1.0f};
            if (ca.w == 0.0f || cb.w == 0.0f || cc.w == 0.0f) continue;
            ca.x /= ca.w; ca.y /= ca.w; ca.z /= ca.w;
            cb.x /= cb.w; cb.y /= cb.w; cb.z /= cb.w;
            cc.x /= cc.w; cc.y /= cc.w; cc.z /= cc.w;

            Vec3 sa{
                (ca.x * 0.5f + 0.5f) * target.width(),
                (0.5f - ca.y * 0.5f) * target.height(),
                ca.z
            };
            Vec3 sb{
                (cb.x * 0.5f + 0.5f) * target.width(),
                (0.5f - cb.y * 0.5f) * target.height(),
                cb.z
            };
            Vec3 sc{
                (cc.x * 0.5f + 0.5f) * target.width(),
                (0.5f - cc.y * 0.5f) * target.height(),
                cc.z
            };

            if (((sb.x - sa.x) * (sc.y - sa.y) - (sb.y - sa.y) * (sc.x - sa.x)) >= 0.0f) continue;

            const Vec3 worldNormal = (vb.position - va.position).cross(vc.position - va.position).normalized();
            const Vec3 lightDirection = Vec3{-0.35f, 0.75f, -0.55f}.normalized();
            float intensity = worldNormal.dot(lightDirection) * 0.75f + 0.25f;

            int minX = std::max(0, static_cast<int>(std::floor(std::min({sa.x, sb.x, sc.x}))));
            int maxX = std::min(target.width() - 1, static_cast<int>(std::ceil(std::max({sa.x, sb.x, sc.x}))));
            int minY = std::max(0, static_cast<int>(std::floor(std::min({sa.y, sb.y, sc.y}))));
            int maxY = std::min(target.height() - 1, static_cast<int>(std::ceil(std::max({sa.y, sb.y, sc.y}))));

            for (int y = minY; y <= maxY; ++y) {
                for (int x = minX; x <= maxX; ++x) {
                    const Vec3 weights = barycentric(sa, sb, sc, x + 0.5f, y + 0.5f);
                    if (weights.x < 0.0f || weights.y < 0.0f || weights.z < 0.0f) continue;
                    const float depth = sa.z * weights.x + sb.z * weights.y + sc.z * weights.z;
                    const std::size_t index = static_cast<std::size_t>(y * target.width() + x);
                    if (depth < depth_[index]) {
                        depth_[index] = depth;
                        target.pixels()[index] = rgb(shade(model.color, intensity));
                    }
                }
            }
        }
    }
}

} // namespace engine
