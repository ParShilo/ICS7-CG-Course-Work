#ifndef MESH_HPP
#define MESH_HPP

#include "../math/Vec3.hpp"
#include <vector>
#include <utility>

class Vertex
{
private:
    Vec3 m_position;
    Vec3 m_normal;

public:
    Vertex() = default;

    Vertex(const Vec3& position, const Vec3& normal) : m_position(position), m_normal(normal) {}

    const Vec3& getPosition() const
    {
        return m_position;
    }

    const Vec3& getNormal() const
    {
        return m_normal;
    }
};

class Face
{
private:
    Vertex m_vertices[3];
    Vec3 m_faceNormal;

public:
    Face() = default;

    Face(const Vertex& v0, const Vertex& v1, const Vertex& v2)
    {
        m_vertices[0] = v0;
        m_vertices[1] = v1;
        m_vertices[2] = v2;

        Vec3 edge1 = v1.getPosition() - v0.getPosition();
        Vec3 edge2 = v2.getPosition() - v0.getPosition();
        m_faceNormal = Vec3::cross(edge1, edge2).normalized();

        Vec3 avgNormal = v0.getNormal() + v1.getNormal() + v2.getNormal();
        if (Vec3::dot(m_faceNormal, avgNormal) < 0.0f)
        {
            std::swap(m_vertices[1], m_vertices[2]);
            m_faceNormal = -m_faceNormal;
        }
    }

    const Vertex& getVertex(int index) const
    {
        return m_vertices[index];
    }

    const Vec3& getFaceNormal() const
    {
        return m_faceNormal;
    }
};

class Mesh
{
private:
    std::vector<Face> m_faces;

public:
    Mesh() = default;

    void reserve(size_t count)
    {
        m_faces.reserve(count);
    }

    void addFace(const Vertex& v0, const Vertex& v1, const Vertex& v2)
    {
        m_faces.emplace_back(v0, v1, v2);
    }

    const std::vector<Face>& getFaces() const
    {
        return m_faces;
    }
};

#endif