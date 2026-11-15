#ifndef MOLECULE_FACTORY_HPP
#define MOLECULE_FACTORY_HPP

#include "Molecule.hpp"
#include <memory>
#include <vector>
#include <cmath>

class IMoleculePresetBuilder
{
public:
    virtual ~IMoleculePresetBuilder() = default;
    virtual Molecule build() const = 0;
};

// 1. Метан (CH4)
class MethanePresetBuilder : public IMoleculePresetBuilder
{
public:
    Molecule build() const override
    {
        Molecule mol("Метан (CH4)");
        const float d = 0.866025f;

        mol.addAtom(Vec3(0.0f, 0.0f, 0.0f), ElementType::Carbon);
        mol.addAtom(Vec3( d,  d,  d), ElementType::Hydrogen);
        mol.addAtom(Vec3( d, -d, -d), ElementType::Hydrogen);
        mol.addAtom(Vec3(-d,  d, -d), ElementType::Hydrogen);
        mol.addAtom(Vec3(-d, -d,  d), ElementType::Hydrogen);

        mol.addBond(0, 1, 1);
        mol.addBond(0, 2, 1);
        mol.addBond(0, 3, 1);
        mol.addBond(0, 4, 1);

        mol.normalizeCenter();
        return mol;
    }
};

// 2. Этилен (C2H4)
class EthylenePresetBuilder : public IMoleculePresetBuilder
{
public:
    Molecule build() const override
    {
        Molecule mol("Этилен (C2H4)");

        mol.addAtom(Vec3(-0.90f, 0.0f, 0.0f), ElementType::Carbon);
        mol.addAtom(Vec3( 0.90f, 0.0f, 0.0f), ElementType::Carbon);

        mol.addAtom(Vec3(-1.62f,  1.25f, 0.0f), ElementType::Hydrogen);
        mol.addAtom(Vec3(-1.62f, -1.25f, 0.0f), ElementType::Hydrogen);
        mol.addAtom(Vec3( 1.62f,  1.25f, 0.0f), ElementType::Hydrogen);
        mol.addAtom(Vec3( 1.62f, -1.25f, 0.0f), ElementType::Hydrogen);

        mol.addBond(0, 1, 2);

        mol.addBond(0, 2, 1);
        mol.addBond(0, 3, 1);
        mol.addBond(1, 4, 1);
        mol.addBond(1, 5, 1);

        mol.normalizeCenter();
        return mol;
    }
};

// 3. Бензол (C6H6)
class BenzenePresetBuilder : public IMoleculePresetBuilder
{
public:
    Molecule build() const override
    {
        Molecule mol("Бензол (C6H6)");

        const float pi = 3.14159265358979323846f;
        const float rC = 1.90f;
        const float rH = 3.35f;

        for (int i = 0; i < 6; ++i)
        {
            float angle = static_cast<float>(i) * pi / 3.0f;
            float c = std::cos(angle);
            float s = std::sin(angle);

            mol.addAtom(Vec3(rC * c, rC * s, 0.0f), ElementType::Carbon);
        }

        for (int i = 0; i < 6; ++i)
        {
            float angle = static_cast<float>(i) * pi / 3.0f;
            float c = std::cos(angle);
            float s = std::sin(angle);

            mol.addAtom(Vec3(rH * c, rH * s, 0.0f), ElementType::Hydrogen);
        }

        for (int i = 0; i < 6; ++i)
        {
            int nextC = (i + 1) % 6;
            int bondOrder = (i % 2 == 0) ? 2 : 1;

            mol.addBond(static_cast<size_t>(i), static_cast<size_t>(nextC), bondOrder);
            mol.addBond(static_cast<size_t>(i), static_cast<size_t>(i + 6), 1);
        }

        mol.normalizeCenter();
        return mol;
    }
};

// 4. Циклогексан (C6H12)
class CyclohexanePresetBuilder : public IMoleculePresetBuilder
{
public:
    Molecule build() const override
    {
        Molecule mol("Циклогексан (C6H12)");

        const float pi = 3.14159265358979323846f;
        const float rRing = 1.95f;
        const float yShift = 0.38f;
        const float dCH = 1.45f;

        for (int i = 0; i < 6; ++i)
        {
            float angle = static_cast<float>(i) * pi / 3.0f;
            float sign = (i % 2 == 0) ? 1.0f : -1.0f;

            Vec3 cPos(
                rRing * std::cos(angle),
                sign * yShift,
                rRing * std::sin(angle)
            );
            mol.addAtom(cPos, ElementType::Carbon);
        }

        for (int i = 0; i < 6; ++i)
        {
            float angle = static_cast<float>(i) * pi / 3.0f;
            float sign = (i % 2 == 0) ? 1.0f : -1.0f;
            Vec3 cPos = mol.getAtoms()[static_cast<size_t>(i)].getPosition();

            Vec3 hAxial = cPos + Vec3(0.0f, sign * dCH, 0.0f);

            Vec3 radialOut(std::cos(angle), -sign * 0.33f, std::sin(angle));
            Vec3 hEquatorial = cPos + radialOut.normalized() * dCH;

            mol.addAtom(hAxial, ElementType::Hydrogen);
            mol.addAtom(hEquatorial, ElementType::Hydrogen);
        }

        for (int i = 0; i < 6; ++i)
        {
            size_t currC = static_cast<size_t>(i);
            size_t nextC = static_cast<size_t>((i + 1) % 6);
            size_t hAxIdx = static_cast<size_t>(6 + 2 * i);
            size_t hEqIdx = static_cast<size_t>(6 + 2 * i + 1);

            mol.addBond(currC, nextC, 1);
            mol.addBond(currC, hAxIdx, 1);
            mol.addBond(currC, hEqIdx, 1);
        }

        mol.normalizeCenter();
        return mol;
    }
};

// 5. Адамантан (C10H16)
class AdamantanePresetBuilder : public IMoleculePresetBuilder
{
public:
    Molecule build() const override
    {
        Molecule mol("Адамантан (C10H16)");

        const float a = 1.25f;
        const float dCH = 1.42f;

        Vec3 cTert[4] = {
            Vec3( a,  a,  a),
            Vec3( a, -a, -a),
            Vec3(-a,  a, -a),
            Vec3(-a, -a,  a)
        };

        Vec3 cSec[6] = {
            Vec3( 2.0f * a, 0.0f, 0.0f),
            Vec3(-2.0f * a, 0.0f, 0.0f),
            Vec3(0.0f,  2.0f * a, 0.0f),
            Vec3(0.0f, -2.0f * a, 0.0f),
            Vec3(0.0f, 0.0f,  2.0f * a),
            Vec3(0.0f, 0.0f, -2.0f * a) 
        };

        for (int i = 0; i < 4; ++i)
        {
            mol.addAtom(cTert[i], ElementType::Carbon);
        }
        for (int i = 0; i < 6; ++i)
        {
            mol.addAtom(cSec[i], ElementType::Carbon);
        }

        const size_t cageBonds[12][2] = {
            {0, 4}, {1, 4},
            {2, 5}, {3, 5},
            {0, 6}, {2, 6},
            {1, 7}, {3, 7},
            {0, 8}, {3, 8},
            {1, 9}, {2, 9}
        };

        for (const auto& pair : cageBonds)
        {
            mol.addBond(pair[0], pair[1], 1);
        }

        for (int i = 0; i < 4; ++i)
        {
            Vec3 dirOut = cTert[i].normalized();
            size_t hIdx = mol.getAtoms().size();
            mol.addAtom(cTert[i] + dirOut * dCH, ElementType::Hydrogen);
            mol.addBond(static_cast<size_t>(i), hIdx, 1);
        }

        const size_t bridgeNeighbors[6][2] = {
            {0, 1}, {2, 3}, {0, 2}, {1, 3}, {0, 3}, {1, 2}
        };

        const float cosHalf = 0.57735f;
        const float sinHalf = 0.81650f;

        for (int i = 0; i < 6; ++i)
        {
            size_t cIdx = static_cast<size_t>(4 + i);
            Vec3 posC = cSec[i];
            Vec3 n1 = cTert[bridgeNeighbors[i][0]];
            Vec3 n2 = cTert[bridgeNeighbors[i][1]];

            Vec3 radialOut = posC.normalized();
            Vec3 planeNormal = Vec3::cross(n1 - posC, n2 - posC).normalized();

            Vec3 hDir1 = (radialOut * cosHalf + planeNormal * sinHalf).normalized();
            Vec3 hDir2 = (radialOut * cosHalf - planeNormal * sinHalf).normalized();

            size_t hIdx1 = mol.getAtoms().size();
            mol.addAtom(posC + hDir1 * dCH, ElementType::Hydrogen);
            mol.addBond(cIdx, hIdx1, 1);

            size_t hIdx2 = mol.getAtoms().size();
            mol.addAtom(posC + hDir2 * dCH, ElementType::Hydrogen);
            mol.addBond(cIdx, hIdx2, 1);
        }

        mol.normalizeCenter();
        return mol;
    }
};

// 6. Кофеин (C8H10N4O2)
class CaffeinePresetBuilder : public IMoleculePresetBuilder
{
public:
    Molecule build() const override
    {
        Molecule mol("Кофеин (C8H10N4O2)");

        const float scale = 1.32f;

        mol.addAtom(Vec3(-1.21f,  0.70f, 0.0f) * scale, ElementType::Nitrogen);
        mol.addAtom(Vec3(-1.21f, -0.70f, 0.0f) * scale, ElementType::Carbon);  
        mol.addAtom(Vec3( 0.00f, -1.40f, 0.0f) * scale, ElementType::Nitrogen);
        mol.addAtom(Vec3( 1.21f, -0.70f, 0.0f) * scale, ElementType::Carbon);  
        mol.addAtom(Vec3( 1.21f,  0.70f, 0.0f) * scale, ElementType::Carbon);  
        mol.addAtom(Vec3( 0.00f,  1.40f, 0.0f) * scale, ElementType::Carbon);  

        mol.addAtom(Vec3( 2.54f,  1.13f, 0.0f) * scale, ElementType::Nitrogen);
        mol.addAtom(Vec3( 3.36f,  0.00f, 0.0f) * scale, ElementType::Carbon);  
        mol.addAtom(Vec3( 2.54f, -1.13f, 0.0f) * scale, ElementType::Nitrogen);

        mol.addAtom(Vec3(-2.30f, -1.33f, 0.0f) * scale, ElementType::Oxygen);
        mol.addAtom(Vec3( 0.00f,  2.66f, 0.0f) * scale, ElementType::Oxygen);

        mol.addAtom(Vec3(-2.48f,  1.43f, 0.0f) * scale, ElementType::Carbon);
        mol.addAtom(Vec3( 0.00f, -2.86f, 0.0f) * scale, ElementType::Carbon);
        mol.addAtom(Vec3( 2.99f,  2.52f, 0.0f) * scale, ElementType::Carbon);

        mol.addAtom(Vec3( 4.44f,  0.00f, 0.0f) * scale, ElementType::Hydrogen);

        mol.addBond(0, 1, 1);
        mol.addBond(1, 2, 1);
        mol.addBond(2, 3, 1);
        mol.addBond(3, 4, 2);
        mol.addBond(4, 5, 1);
        mol.addBond(5, 0, 1);

        mol.addBond(4, 6, 1);
        mol.addBond(6, 7, 1);
        mol.addBond(7, 8, 2);
        mol.addBond(8, 3, 1);

        mol.addBond(1, 9,  2);
        mol.addBond(5, 10, 2);

        mol.addBond(0, 11, 1);
        mol.addBond(2, 12, 1);
        mol.addBond(6, 13, 1);
        mol.addBond(7, 14, 1);

        addMethylHydrogens(mol, 11, 0);
        addMethylHydrogens(mol, 12, 2);
        addMethylHydrogens(mol, 13, 6);

        mol.normalizeCenter();
        return mol;
    }

private:
    static void addMethylHydrogens(Molecule& mol, size_t carbonIdx, size_t nitrogenIdx)
    {
        Vec3 posC = mol.getAtoms()[carbonIdx].getPosition();
        Vec3 posN = mol.getAtoms()[nitrogenIdx].getPosition();

        Vec3 axis = (posC - posN).normalized();
        Vec3 perpZ(0.0f, 0.0f, 1.0f);
        Vec3 perpXY = Vec3::cross(axis, perpZ).normalized();

        const float dCH = 1.12f;
        const float cosTet = 0.33333f;
        const float sinTet = 0.94281f;
        const float twoPiOver3 = 2.0943951f;

        for (int k = 0; k < 3; ++k)
        {
            float phi = static_cast<float>(k) * twoPiOver3;
            Vec3 radial = perpXY * std::cos(phi) + perpZ * std::sin(phi);
            Vec3 hDir = (axis * cosTet + radial * sinTet).normalized();

            size_t hIdx = mol.getAtoms().size();
            mol.addAtom(posC + hDir * dCH, ElementType::Hydrogen);
            mol.addBond(carbonIdx, hIdx, 1);
        }
    }
};

class MoleculeFactory
{
public:
    static std::vector<Molecule> createAllPresets()
    {
        std::vector<std::unique_ptr<IMoleculePresetBuilder>> builders;
        builders.push_back(std::make_unique<MethanePresetBuilder>());
        builders.push_back(std::make_unique<EthylenePresetBuilder>());
        builders.push_back(std::make_unique<BenzenePresetBuilder>());
        builders.push_back(std::make_unique<CyclohexanePresetBuilder>());
        builders.push_back(std::make_unique<AdamantanePresetBuilder>());
        builders.push_back(std::make_unique<CaffeinePresetBuilder>());

        std::vector<Molecule> molecules;
        molecules.reserve(builders.size());

        for (const auto& builder : builders)
        {
            molecules.push_back(builder->build());
        }

        return molecules;
    }
};

#endif