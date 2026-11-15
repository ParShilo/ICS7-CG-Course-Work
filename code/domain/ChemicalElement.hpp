#ifndef CHEMICAL_ELEMENT_HPP
#define CHEMICAL_ELEMENT_HPP

#include "../math/Color.hpp"

enum class ElementType
{
    Hydrogen,
    Carbon,
    Nitrogen,
    Oxygen
};

class ChemicalElement
{
private:
    ElementType m_type;
    float m_radius;
    Color m_color;

public:
    ChemicalElement(ElementType type, float radius, const Color& color) : m_type(type), m_radius(radius), m_color(color) {}

    ElementType getType() const
    {
        return m_type;
    }

    float getRadius() const
    {
        return m_radius;
    }

    const Color& getColor() const
    {
        return m_color;
    }

    static ChemicalElement create(ElementType type)
    {
        switch (type)
        {
            case ElementType::Hydrogen:
                return ChemicalElement(type, 0.32f, Color(245, 247, 252));
            case ElementType::Carbon:
                return ChemicalElement(type, 0.50f, Color(46, 184, 138));
            case ElementType::Nitrogen:
                return ChemicalElement(type, 0.48f, Color(65, 130, 245));
            case ElementType::Oxygen:
                return ChemicalElement(type, 0.46f, Color(238, 68, 68));
            default:
                return ChemicalElement(type, 0.45f, Color(190, 195, 205));
        }
    }
};

#endif