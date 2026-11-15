#ifndef ISHADER_HPP
#define ISHADER_HPP

#include "../math/Vec3.hpp"
#include "../math/Color.hpp"
#include <cmath>
#include <algorithm>

class IShader
{
public:
    virtual ~IShader() = default;

    virtual float computeVertexIntensity(
        const Vec3& worldNormal,
        const Vec3& viewDirection) const = 0;

    virtual uint32_t computePixelColor(
        const Color& baseColor,
        const float vertexIntensities[3],
        float alpha,
        float beta,
        float gamma) const = 0;
};

class GouraudCameraShader : public IShader
{
private:
    float m_ka;
    float m_kd;

public:
    GouraudCameraShader(float ka = 0.22f, float kd = 0.78f)
        : m_ka(ka), m_kd(kd)
    {
    }

    float computeVertexIntensity(
        const Vec3& worldNormal,
        const Vec3& viewDirection) const override
    {
        float cosTheta = std::abs(Vec3::dot(worldNormal, viewDirection));
        return std::clamp(m_ka + m_kd * cosTheta, 0.0f, 1.0f);
    }

    uint32_t computePixelColor(
        const Color& baseColor,
        const float vertexIntensities[3],
        float alpha,
        float beta,
        float gamma) const override
    {
        float interpolatedIntensity =
            alpha * vertexIntensities[0] +
            beta  * vertexIntensities[1] +
            gamma * vertexIntensities[2];

        return baseColor.toArgb32(interpolatedIntensity);
    }
};

#endif