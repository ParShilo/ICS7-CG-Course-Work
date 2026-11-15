#ifndef SCENE_OBJECT_HPP
#define SCENE_OBJECT_HPP

#include "Mesh.hpp"
#include "../math/Mat4.hpp"
#include "../math/Color.hpp"
#include <memory>
#include <vector>

class SceneObject
{
private:
    std::shared_ptr<const Mesh> m_mesh;
    Mat4 m_modelMatrix;
    Mat4 m_normalMatrix;
    Color m_color;

public:
    SceneObject(
        std::shared_ptr<const Mesh> mesh,
        const Mat4& modelMatrix,
        const Mat4& normalMatrix,
        const Color& color) : m_mesh(std::move(mesh)), m_modelMatrix(modelMatrix), m_normalMatrix(normalMatrix), m_color(color) {}

    const std::shared_ptr<const Mesh>& getMesh() const
    {
        return m_mesh;
    }

    const Mat4& getModelMatrix() const
    {
        return m_modelMatrix;
    }

    const Mat4& getNormalMatrix() const
    {
        return m_normalMatrix;
    }

    const Color& getColor() const
    {
        return m_color;
    }
};

class Scene
{
private:
    std::vector<SceneObject> m_objects;
    float m_boundingRadius;

public:
    Scene() : m_boundingRadius(1.0f) {}

    void clear()
    {
        m_objects.clear();
    }

    void addObject(const SceneObject& object)
    {
        m_objects.push_back(object);
    }

    void setBoundingRadius(float radius)
    {
        m_boundingRadius = radius;
    }

    float getBoundingRadius() const
    {
        return m_boundingRadius;
    }

    const std::vector<SceneObject>& getObjects() const
    {
        return m_objects;
    }
};

#endif