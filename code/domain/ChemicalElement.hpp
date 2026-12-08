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
                return ChemicalElement(type, 0.32f, Color(240, 240, 240));
            case ElementType::Carbon:
                return ChemicalElement(type, 0.50f, Color(95, 95, 95));
            case ElementType::Nitrogen:
                return ChemicalElement(type, 0.48f, Color(48, 80, 248));
            case ElementType::Oxygen:
                return ChemicalElement(type, 0.46f, Color(230, 45, 45));
            default:
                return ChemicalElement(type, 0.45f, Color(190, 195, 205));
        }
    }
};

#endif