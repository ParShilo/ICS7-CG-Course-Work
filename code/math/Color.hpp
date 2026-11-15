#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>
#include <algorithm>

class Color
{
private:
    uint8_t m_r;
    uint8_t m_g;
    uint8_t m_b;

public:
    Color() : m_r(255), m_g(255), m_b(255) {}

    Color(uint8_t r, uint8_t g, uint8_t b) : m_r(r), m_g(g), m_b(b) {}

    uint8_t r() const
    {
        return m_r;
    }

    uint8_t g() const
    {
        return m_g;
    }

    uint8_t b() const
    {
        return m_b;
    }

    uint32_t toArgb32(float intensity = 1.0f) const
    {
        float clamped = std::clamp(intensity, 0.0f, 1.0f);
        uint32_t red   = static_cast<uint32_t>(static_cast<float>(m_r) * clamped);
        uint32_t green = static_cast<uint32_t>(static_cast<float>(m_g) * clamped);
        uint32_t blue  = static_cast<uint32_t>(static_cast<float>(m_b) * clamped);

        return (0xFFu << 24) | (red << 16) | (green << 8) | blue;
    }
};

#endif