#ifndef SOFTWARE_RENDERER_HPP
#define SOFTWARE_RENDERER_HPP

#include "../geometry/SceneObject.hpp"
#include "Camera.hpp"
#include "FrameBuffer.hpp"
#include "IShader.hpp"
#include "ThreadPool.hpp"
#include <memory>
#include <vector>
#include <cmath>
#include <algorithm>

struct ProjectedTriangle
{
    float x[3];
    float y[3];
    float z[3];
    float intensity[3];
    Color baseColor;
    float invArea;
    int minX;
    int maxX;
    int minY;
    int maxY;
};

class SoftwareRenderer
{
private:
    ThreadPool m_threadPool;
    std::unique_ptr<IShader> m_shader;
    std::vector<ProjectedTriangle> m_projectedTris;
    int m_tileSize;

public:
    explicit SoftwareRenderer(unsigned int numThreads = std::thread::hardware_concurrency()) : m_threadPool(numThreads), m_shader(std::make_unique<GouraudCameraShader>()), m_tileSize(64) {}

    void setShader(std::unique_ptr<IShader> shader)
    {
        if (shader)
        {
            m_shader = std::move(shader);
        }
    }

    void renderScene(
        const Scene& scene,
        const Camera& camera,
        float sceneRotationY,
        FrameBuffer& frameBuffer)
    {
        int width = frameBuffer.getWidth();
        int height = frameBuffer.getHeight();
        if (width <= 0 || height <= 0)
        {
            return;
        }

        // Блок A2: Пространственные преобразования и отсечение нелицевых граней
        processGeometry(scene, camera, sceneRotationY, width, height);

        // Блок A3: Многопоточная тайловая растеризация с Z-буфером
        int tilesX = (width + m_tileSize - 1) / m_tileSize;
        int tilesY = (height + m_tileSize - 1) / m_tileSize;
        int totalTiles = tilesX * tilesY;

        const uint32_t backgroundColor = 0xFF1E2229u;

        m_threadPool.parallelFor(totalTiles, [&](int tileIdx)
        {
            int ty = tileIdx / tilesX;
            int tx = tileIdx % tilesX;

            int x0 = tx * m_tileSize;
            int y0 = ty * m_tileSize;
            int x1 = std::min(width, x0 + m_tileSize);
            int y1 = std::min(height, y0 + m_tileSize);

            frameBuffer.clearTile(x0, y0, x1, y1, backgroundColor);
            rasterizeTile(x0, y0, x1, y1, frameBuffer);
        });
    }

private:
    static float edgeFunction(float ax, float ay, float bx, float by, float px, float py)
    {
        return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
    }

    void processGeometry(
        const Scene& scene,
        const Camera& camera,
        float sceneRotationY,
        int width,
        int height)
    {
        m_projectedTris.clear();

        float aspect = static_cast<float>(width) / static_cast<float>(height);
        Mat4 sceneRotMat = Mat4::rotationY(sceneRotationY);
        Mat4 vpMat = camera.getProjectionMatrix(aspect) * camera.getViewMatrix();

        Vec3 camPos = camera.getPosition();
        Vec3 camDir = camera.getViewDirection();

        const float halfW = 0.5f * static_cast<float>(width);
        const float halfH = 0.5f * static_cast<float>(height);

        for (const auto& obj : scene.getObjects())
        {
            const auto& meshPtr = obj.getMesh();
            if (!meshPtr)
            {
                continue;
            }

            Mat4 worldMat = sceneRotMat * obj.getModelMatrix();
            Mat4 worldNormalMat = sceneRotMat * obj.getNormalMatrix();
            Color objColor = obj.getColor();

            for (const auto& face : meshPtr->getFaces())
            {
                Vec3 worldFaceNormal = worldNormalMat.transformDirection(face.getFaceNormal()).normalized();
                Vec3 worldV0 = worldMat.transformPoint(face.getVertex(0).getPosition());

                Vec3 viewRay = worldV0 - camPos;
                if (Vec3::dot(viewRay, worldFaceNormal) >= 0.0f)
                    continue;

                Vec3 worldV1 = worldMat.transformPoint(face.getVertex(1).getPosition());
                Vec3 worldV2 = worldMat.transformPoint(face.getVertex(2).getPosition());

                Vec4 clip0 = vpMat.transform(Vec4(worldV0, 1.0f));
                Vec4 clip1 = vpMat.transform(Vec4(worldV1, 1.0f));
                Vec4 clip2 = vpMat.transform(Vec4(worldV2, 1.0f));

                if (clip0.w <= 0.1f || clip1.w <= 0.1f || clip2.w <= 0.1f)
                    continue;

                ProjectedTriangle pt;
                pt.baseColor = objColor;

                const Vec4 clips[3] = { clip0, clip1, clip2 };
                for (int k = 0; k < 3; ++k)
                {
                    float invW = 1.0f / clips[k].w;
                    float xNdc = clips[k].x * invW;
                    float yNdc = clips[k].y * invW;
                    float zNdc = clips[k].z * invW;

                    pt.x[k] = halfW * (xNdc + 1.0f);
                    pt.y[k] = halfH * (1.0f - yNdc);
                    pt.z[k] = zNdc;

                    Vec3 vNormal = worldNormalMat.transformDirection(face.getVertex(k).getNormal()).normalized();
                    pt.intensity[k] = m_shader->computeVertexIntensity(vNormal, camDir);
                }

                float area = edgeFunction(pt.x[0], pt.y[0], pt.x[1], pt.y[1], pt.x[2], pt.y[2]);
                if (std::abs(area) < 1e-4f)
                    continue;

                if (area < 0.0f)
                {
                    std::swap(pt.x[1], pt.x[2]);
                    std::swap(pt.y[1], pt.y[2]);
                    std::swap(pt.z[1], pt.z[2]);
                    std::swap(pt.intensity[1], pt.intensity[2]);
                    area = -area;
                }

                pt.invArea = 1.0f / area;

                float minXf = std::min({ pt.x[0], pt.x[1], pt.x[2] });
                float maxXf = std::max({ pt.x[0], pt.x[1], pt.x[2] });
                float minYf = std::min({ pt.y[0], pt.y[1], pt.y[2] });
                float maxYf = std::max({ pt.y[0], pt.y[1], pt.y[2] });

                pt.minX = std::max(0, static_cast<int>(std::floor(minXf)));
                pt.maxX = std::min(width - 1, static_cast<int>(std::ceil(maxXf)));
                pt.minY = std::max(0, static_cast<int>(std::floor(minYf)));
                pt.maxY = std::min(height - 1, static_cast<int>(std::ceil(maxYf)));

                if (pt.minX <= pt.maxX && pt.minY <= pt.maxY)
                    m_projectedTris.push_back(pt);
            }
        }
    }

    void rasterizeTile(int tileX0, int tileY0, int tileX1, int tileY1, FrameBuffer& fb)
    {
        for (const auto& tri : m_projectedTris)
        {
            if (tri.maxX < tileX0 || tri.minX >= tileX1 || tri.maxY < tileY0 || tri.minY >= tileY1)
                continue;

            int startX = std::max(tri.minX, tileX0);
            int endX = std::min(tri.maxX, tileX1 - 1);
            int startY = std::max(tri.minY, tileY0);
            int endY = std::min(tri.maxY, tileY1 - 1);

            for (int y = startY; y <= endY; ++y)
            {
                uint32_t* colorRow = fb.getColorRow(y);
                float* zRow = fb.getZRow(y);
                float py = static_cast<float>(y) + 0.5f;

                for (int x = startX; x <= endX; ++x)
                {
                    float px = static_cast<float>(x) + 0.5f;

                    float w0 = edgeFunction(tri.x[1], tri.y[1], tri.x[2], tri.y[2], px, py);
                    float w1 = edgeFunction(tri.x[2], tri.y[2], tri.x[0], tri.y[0], px, py);
                    float w2 = edgeFunction(tri.x[0], tri.y[0], tri.x[1], tri.y[1], px, py);

                    if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                    {
                        float alpha = w0 * tri.invArea;
                        float beta  = w1 * tri.invArea;
                        float gamma = 1.0f - alpha - beta;

                        float z = alpha * tri.z[0] + beta * tri.z[1] + gamma * tri.z[2];
                        if (z < zRow[x])
                        {
                            zRow[x] = z;
                            colorRow[x] = m_shader->computePixelColor(
                                tri.baseColor,
                                tri.intensity,
                                alpha,
                                beta,
                                gamma
                            );
                        }
                    }
                }
            }
        }
    }
};

#endif