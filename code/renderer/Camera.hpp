#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "../math/Vec3.hpp"
#include "../math/Mat4.hpp"
#include <cmath>
#include <algorithm>

class Camera
{
private:
    Vec3 m_position;
    Vec3 m_target;
    Vec3 m_up;
    float m_fovYRad;
    float m_zNear;
    float m_zFar;

public:
    Camera()
        : m_position(0.0f, 1.5f, 6.0f),
          m_target(0.0f, 0.0f, 0.0f),
          m_up(0.0f, 1.0f, 0.0f),
          m_fovYRad(45.0f * 3.1415926535f / 180.0f),
          m_zNear(0.1f),
          m_zFar(100.0f)
    {
    }

    void fitToBoundingRadius(float radius)
    {
        float safeRadius = std::max(1.0f, radius);
        float sinHalfFov = std::sin(m_fovYRad * 0.5f);
        float distance = (safeRadius / sinHalfFov) * 1.25f;

        m_target = Vec3(0.0f, 0.0f, 0.0f);
        m_position = Vec3(0.0f, distance * 0.28f, distance * 0.96f);
        m_zNear = std::max(0.1f, distance - safeRadius * 2.5f);
        m_zFar = distance + safeRadius * 2.5f;
    }

    Mat4 getViewMatrix() const
    {
        return Mat4::lookAt(m_position, m_target, m_up);
    }

    Mat4 getProjectionMatrix(float aspect) const
    {
        return Mat4::perspective(m_fovYRad, aspect, m_zNear, m_zFar);
    }

    const Vec3& getPosition() const
    {
        return m_position;
    }

    Vec3 getViewDirection() const
    {
        return (m_target - m_position).normalized();
    }
};

#endif