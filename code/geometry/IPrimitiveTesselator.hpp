#ifndef IPRIMITIVE_TESSELATOR_HPP
#define IPRIMITIVE_TESSELATOR_HPP

#include "Mesh.hpp"
#include <memory>
#include <cmath>
#include <algorithm>

class IPrimitiveTesselator
{
public:
    virtual ~IPrimitiveTesselator() = default;
    virtual std::shared_ptr<Mesh> generate(int approxLevel) const = 0;
};

class UvSphereTesselator : public IPrimitiveTesselator
{
public:
    std::shared_ptr<Mesh> generate(int approxLevel) const override
    {
        int n = std::max(4, approxLevel);
        auto mesh = std::make_shared<Mesh>();
        mesh->reserve(static_cast<size_t>(2 * n * n));

        const float pi = 3.14159265358979323846f;
        float dTheta = pi / static_cast<float>(n);
        float dPhi = 2.0f * pi / static_cast<float>(n);

        for (int i = 0; i < n; ++i)
        {
            float theta0 = static_cast<float>(i) * dTheta;
            float theta1 = static_cast<float>(i + 1) * dTheta;

            for (int j = 0; j < n; ++j)
            {
                float phi0 = static_cast<float>(j) * dPhi;
                float phi1 = static_cast<float>(j + 1) * dPhi;

                Vertex p00 = createSphereVertex(theta0, phi0);
                Vertex p10 = createSphereVertex(theta1, phi0);
                Vertex p11 = createSphereVertex(theta1, phi1);
                Vertex p01 = createSphereVertex(theta0, phi1);

                if (i != 0)
                    mesh->addFace(p00, p01, p10);
                if (i != n - 1)
                    mesh->addFace(p01, p11, p10);
            }
        }

        return mesh;
    }

private:
    static Vertex createSphereVertex(float theta, float phi)
    {
        float sinT = std::sin(theta);
        float cosT = std::cos(theta);
        float sinP = std::sin(phi);
        float cosP = std::cos(phi);

        Vec3 p(sinT * cosP, cosT, sinT * sinP);
        return Vertex(p, p);
    }
};

class CylinderTesselator : public IPrimitiveTesselator
{
public:
    std::shared_ptr<Mesh> generate(int approxLevel) const override
    {
        int n = std::max(4, approxLevel);
        auto mesh = std::make_shared<Mesh>();
        mesh->reserve(static_cast<size_t>(2 * n));

        const float pi = 3.14159265358979323846f;
        float dPhi = 2.0f * pi / static_cast<float>(n);

        for (int j = 0; j < n; ++j)
        {
            float phi0 = static_cast<float>(j) * dPhi;
            float phi1 = static_cast<float>(j + 1) * dPhi;

            float c0 = std::cos(phi0);
            float s0 = std::sin(phi0);
            float c1 = std::cos(phi1);
            float s1 = std::sin(phi1);

            Vec3 n0(c0, s0, 0.0f);
            Vec3 n1(c1, s1, 0.0f);

            Vertex b0(Vec3(c0, s0, 0.0f), n0);
            Vertex b1(Vec3(c1, s1, 0.0f), n1);
            Vertex t0(Vec3(c0, s0, 1.0f), n0);
            Vertex t1(Vec3(c1, s1, 1.0f), n1);

            mesh->addFace(b0, b1, t0);
            mesh->addFace(b1, t1, t0);
        }

        return mesh;
    }
};

#endif