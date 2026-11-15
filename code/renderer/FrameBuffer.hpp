#ifndef FRAME_BUFFER_HPP
#define FRAME_BUFFER_HPP

#include <vector>
#include <cstdint>
#include <limits>
#include <algorithm>

class FrameBuffer
{
private:
    int m_width;
    int m_height;
    uint32_t* m_colorBuffer;
    std::vector<float> m_zBuffer;

public:
    FrameBuffer()
        : m_width(0), m_height(0), m_colorBuffer(nullptr)
    {
    }

    void attach(int width, int height, uint32_t* rawPixels)
    {
        m_width = width;
        m_height = height;
        m_colorBuffer = rawPixels;

        size_t totalPixels = static_cast<size_t>(width) * static_cast<size_t>(height);
        if (m_zBuffer.size() != totalPixels)
        {
            m_zBuffer.resize(totalPixels, std::numeric_limits<float>::max());
        }
    }

    void clearTile(int x0, int y0, int x1, int y1, uint32_t bgColor)
    {
        const float maxZ = std::numeric_limits<float>::max();

        for (int y = y0; y < y1; ++y)
        {
            size_t rowOffset = static_cast<size_t>(y) * static_cast<size_t>(m_width);
            uint32_t* colorRow = m_colorBuffer + rowOffset;
            float* zRow = m_zBuffer.data() + rowOffset;

            std::fill(colorRow + x0, colorRow + x1, bgColor);
            std::fill(zRow + x0, zRow + x1, maxZ);
        }
    }

    int getWidth() const
    {
        return m_width;
    }

    int getHeight() const
    {
        return m_height;
    }

    uint32_t* getColorRow(int y)
    {
        return m_colorBuffer + static_cast<size_t>(y) * static_cast<size_t>(m_width);
    }

    float* getZRow(int y)
    {
        return m_zBuffer.data() + static_cast<size_t>(y) * static_cast<size_t>(m_width);
    }
};

#endif