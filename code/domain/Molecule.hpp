#ifndef MOLECULE_HPP
#define MOLECULE_HPP

#include "ChemicalElement.hpp"
#include "../math/Vec3.hpp"
#include <string>
#include <vector>
#include <algorithm>

class Atom
{
private:
    Vec3 m_position;
    ChemicalElement m_element;

public:
    Atom(const Vec3& position, ElementType elementType) : m_position(position), m_element(ChemicalElement::create(elementType)) {}

    const Vec3& getPosition() const
    {
        return m_position;
    }

    void setPosition(const Vec3& pos)
    {
        m_position = pos;
    }

    const ChemicalElement& getElement() const
    {
        return m_element;
    }
};

class Bond
{
private:
    size_t m_firstAtomIdx;
    size_t m_secondAtomIdx;
    int m_order;

public:
    Bond(size_t firstAtomIdx, size_t secondAtomIdx, int order = 1) : m_firstAtomIdx(firstAtomIdx), m_secondAtomIdx(secondAtomIdx), m_order(std::clamp(order, 1, 3)) {}

    size_t getFirstAtomIdx() const
    {
        return m_firstAtomIdx;
    }

    size_t getSecondAtomIdx() const
    {
        return m_secondAtomIdx;
    }

    int getOrder() const
    {
        return m_order;
    }
};

class Molecule
{
private:
    std::string m_name;
    std::vector<Atom> m_atoms;
    std::vector<Bond> m_bonds;

public:
    explicit Molecule(const std::string& name) : m_name(name) {}

    void addAtom(const Vec3& position, ElementType elementType)
    {
        m_atoms.emplace_back(position, elementType);
    }

    void addBond(size_t firstIdx, size_t secondIdx, int order = 1)
    {
        m_bonds.emplace_back(firstIdx, secondIdx, order);
    }

    void normalizeCenter()
    {
        if (m_atoms.empty())
            return;

        Vec3 center(0.0f, 0.0f, 0.0f);
        for (const auto& atom : m_atoms)
            center += atom.getPosition();
        center = center * (1.0f / static_cast<float>(m_atoms.size()));

        for (auto& atom : m_atoms)
            atom.setPosition(atom.getPosition() - center);
    }

    float calculateBoundingRadius() const
    {
        float maxRadius = 1.0f;
        for (const auto& atom : m_atoms)
        {
            float dist = atom.getPosition().length() + atom.getElement().getRadius();
            if (dist > maxRadius)
                maxRadius = dist;
        }
        return maxRadius;
    }

    const std::string& getName() const
    {
        return m_name;
    }

    const std::vector<Atom>& getAtoms() const
    {
        return m_atoms;
    }

    const std::vector<Bond>& getBonds() const
    {
        return m_bonds;
    }
};

#endif