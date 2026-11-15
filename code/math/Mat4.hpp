#ifndef MAT4_HPP
#define MAT4_HPP

#include "Vec3.hpp"
#include <cmath>
#include <cstring>
#include <algorithm>

class Mat4
{
private:
    float m_data[4][4];

public:
    Mat4()
    {
        std::memset(m_data, 0, sizeof(m_data));
    }

    static Mat4 identity()
    {
        Mat4 res;
        res.m_data[0][0] = 1.0f;
        res.m_data[1][1] = 1.0f;
        res.m_data[2][2] = 1.0f;
        res.m_data[3][3] = 1.0f;
        return res;
    }

    static Mat4 translation(const Vec3& t)
    {
        Mat4 res = identity();
        res.m_data[0][3] = t.x;
        res.m_data[1][3] = t.y;
        res.m_data[2][3] = t.z;
        return res;
    }

    static Mat4 scale(float sx, float sy, float sz)
    {
        Mat4 res;
        res.m_data[0][0] = sx;
        res.m_data[1][1] = sy;
        res.m_data[2][2] = sz;
        res.m_data[3][3] = 1.0f;
        return res;
    }

    static Mat4 rotationY(float angleRad)
    {
        Mat4 res = identity();
        float c = std::cos(angleRad);
        float s = std::sin(angleRad);

        res.m_data[0][0] = c;
        res.m_data[0][2] = s;
        res.m_data[2][0] = -s;
        res.m_data[2][2] = c;
        return res;
    }

    static Mat4 alignZToVector(const Vec3& d)
    {
        Vec3 ez(0.0f, 0.0f, 1.0f);
        float cosA = Vec3::dot(ez, d);

        if (cosA > 0.9999f)
        {
            return identity();
        }

        if (cosA < -0.9999f)
        {
            Mat4 res = identity();
            res.m_data[1][1] = -1.0f;
            res.m_data[2][2] = -1.0f;
            return res;
        }

        Vec3 u = Vec3::cross(ez, d).normalized();
        float sinA = std::sqrt(std::max(0.0f, 1.0f - cosA * cosA));
        float oneMinusCos = 1.0f - cosA;

        Mat4 res = identity();
        res.m_data[0][0] = cosA + u.x * u.x * oneMinusCos;
        res.m_data[0][1] = u.x * u.y * oneMinusCos - u.z * sinA;
        res.m_data[0][2] = u.x * u.z * oneMinusCos + u.y * sinA;

        res.m_data[1][0] = u.y * u.x * oneMinusCos + u.z * sinA;
        res.m_data[1][1] = cosA + u.y * u.y * oneMinusCos;
        res.m_data[1][2] = u.y * u.z * oneMinusCos - u.x * sinA;

        res.m_data[2][0] = u.z * u.x * oneMinusCos - u.y * sinA;
        res.m_data[2][1] = u.z * u.y * oneMinusCos + u.x * sinA;
        res.m_data[2][2] = cosA + u.z * u.z * oneMinusCos;

        return res;
    }

    static Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up)
    {
        Vec3 forward = (eye - target).normalized();
        Vec3 right = Vec3::cross(up, forward).normalized();
        Vec3 trueUp = Vec3::cross(forward, right);

        Mat4 res = identity();
        res.m_data[0][0] = right.x;
        res.m_data[0][1] = right.y;
        res.m_data[0][2] = right.z;
        res.m_data[0][3] = -Vec3::dot(right, eye);

        res.m_data[1][0] = trueUp.x;
        res.m_data[1][1] = trueUp.y;
        res.m_data[1][2] = trueUp.z;
        res.m_data[1][3] = -Vec3::dot(trueUp, eye);

        res.m_data[2][0] = forward.x;
        res.m_data[2][1] = forward.y;
        res.m_data[2][2] = forward.z;
        res.m_data[2][3] = -Vec3::dot(forward, eye);

        return res;
    }

    static Mat4 perspective(float fovYRad, float aspect, float zNear, float zFar)
    {
        Mat4 res;
        float tanHalfFov = std::tan(fovYRad * 0.5f);

        res.m_data[0][0] = 1.0f / (aspect * tanHalfFov);
        res.m_data[1][1] = 1.0f / tanHalfFov;
        res.m_data[2][2] = -(zFar + zNear) / (zFar - zNear);
        res.m_data[2][3] = -(2.0f * zFar * zNear) / (zFar - zNear);
        res.m_data[3][2] = -1.0f;
        res.m_data[3][3] = 0.0f;

        return res;
    }

    Mat4 operator*(const Mat4& other) const
    {
        Mat4 res;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                res.m_data[i][j] =
                    m_data[i][0] * other.m_data[0][j] +
                    m_data[i][1] * other.m_data[1][j] +
                    m_data[i][2] * other.m_data[2][j] +
                    m_data[i][3] * other.m_data[3][j];
            }
        }
        return res;
    }

    Vec4 transform(const Vec4& v) const
    {
        return Vec4(
            m_data[0][0] * v.x + m_data[0][1] * v.y + m_data[0][2] * v.z + m_data[0][3] * v.w,
            m_data[1][0] * v.x + m_data[1][1] * v.y + m_data[1][2] * v.z + m_data[1][3] * v.w,
            m_data[2][0] * v.x + m_data[2][1] * v.y + m_data[2][2] * v.z + m_data[2][3] * v.w,
            m_data[3][0] * v.x + m_data[3][1] * v.y + m_data[3][2] * v.z + m_data[3][3] * v.w
        );
    }

    Vec3 transformPoint(const Vec3& p) const
    {
        Vec4 r = transform(Vec4(p, 1.0f));
        return Vec3(r.x, r.y, r.z);
    }

    Vec3 transformDirection(const Vec3& dir) const
    {
        return Vec3(
            m_data[0][0] * dir.x + m_data[0][1] * dir.y + m_data[0][2] * dir.z,
            m_data[1][0] * dir.x + m_data[1][1] * dir.y + m_data[1][2] * dir.z,
            m_data[2][0] * dir.x + m_data[2][1] * dir.y + m_data[2][2] * dir.z
        );
    }
};

#endif