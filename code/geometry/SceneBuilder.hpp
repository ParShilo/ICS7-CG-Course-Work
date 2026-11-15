#ifndef SCENE_BUILDER_HPP
#define SCENE_BUILDER_HPP

#include "../domain/Molecule.hpp"
#include "IPrimitiveTesselator.hpp"
#include "SceneObject.hpp"
#include <memory>
#include <cmath>
#include <algorithm>

class SceneBuilder
{
private:
    std::unique_ptr<IPrimitiveTesselator> m_sphereTesselator;
    std::unique_ptr<IPrimitiveTesselator> m_cylinderTesselator;

public:
    SceneBuilder() : m_sphereTesselator(std::make_unique<UvSphereTesselator>()), m_cylinderTesselator(std::make_unique<CylinderTesselator>()) {}

    Scene buildMoleculeScene(const Molecule& molecule, int approxLevel) const
    {
        Scene scene;
        scene.setBoundingRadius(molecule.calculateBoundingRadius());

        std::shared_ptr<const Mesh> unitSphere = m_sphereTesselator->generate(approxLevel);
        std::shared_ptr<const Mesh> unitCylinder = m_cylinderTesselator->generate(approxLevel);

        const auto& atoms = molecule.getAtoms();
        const auto& bonds = molecule.getBonds();

        for (const auto& atom : atoms)
        {
            float r = atom.getElement().getRadius();
            Mat4 modelMat = Mat4::translation(atom.getPosition()) * Mat4::scale(r, r, r);
            Mat4 normalMat = Mat4::identity();

            scene.addObject(SceneObject(unitSphere, modelMat, normalMat, atom.getElement().getColor()));
        }

        const Color bondColor(160, 165, 170);
        const float baseBondRadius = 0.14f;

        for (const auto& bond : bonds)
        {
            size_t idx1 = bond.getFirstAtomIdx();
            size_t idx2 = bond.getSecondAtomIdx();
            if (idx1 >= atoms.size() || idx2 >= atoms.size())
                continue;

            Vec3 p1 = atoms[idx1].getPosition();
            Vec3 p2 = atoms[idx2].getPosition();
            Vec3 bondVec = p2 - p1;
            float length = bondVec.length();

            if (length < 1e-5f)
                continue;

            Vec3 dir = bondVec * (1.0f / length);
            Mat4 rotAlign = Mat4::alignZToVector(dir);

            Vec3 helperAxis = (std::abs(dir.y) < 0.9f) ? Vec3(0.0f, 1.0f, 0.0f) : Vec3(1.0f, 0.0f, 0.0f);
            Vec3 perp = Vec3::cross(dir, helperAxis).normalized();

            int order = bond.getOrder();
            float cylRadius = baseBondRadius;
            float spacing = baseBondRadius * 2.4f;

            if (order == 2)
                cylRadius = baseBondRadius * 0.65f;
            else if (order == 3)
                cylRadius = baseBondRadius * 0.50f;

            for (int k = 0; k < order; ++k)
            {
                float offset = 0.0f;
                if (order == 2)
                    offset = (k == 0) ? (-0.5f * spacing) : (0.5f * spacing);
                else if (order == 3)
                    offset = static_cast<float>(k - 1) * spacing;

                Vec3 startPos = p1 + perp * offset;
                Mat4 modelMat = Mat4::translation(startPos) * rotAlign * Mat4::scale(cylRadius, cylRadius, length);

                scene.addObject(SceneObject(unitCylinder, modelMat, rotAlign, bondColor));
            }
        }

        return scene;
    }
};

#endif