#include "domain/MoleculeFactory.hpp"
#include "geometry/SceneBuilder.hpp"
#include "renderer/Camera.hpp"
#include "renderer/FrameBuffer.hpp"
#include "renderer/SoftwareRenderer.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>
#include <vector>

size_t countTotalTriangles(const Scene& scene)
{
    size_t total = 0;
    for (const auto& obj : scene.getObjects())
    {
        if (obj.getMesh())
        {
            total += obj.getMesh()->getFaces().size();
        }
    }
    return total;
}

double measureFrameTimeMs(
    const Scene& scene,
    const Camera& camera,
    unsigned int numThreads,
    int width,
    int height,
    int framesCount)
{
    std::vector<uint32_t> colorData(static_cast<size_t>(width) * static_cast<size_t>(height), 0);
    FrameBuffer fb;
    fb.attach(width, height, colorData.data());

    SoftwareRenderer renderer(numThreads);

    for (int i = 0; i < 5; ++i)
    {
        renderer.renderScene(scene, camera, 0.1f * static_cast<float>(i), fb);
    }

    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < framesCount; ++i)
    {
        float angle = 0.05f * static_cast<float>(i);
        renderer.renderScene(scene, camera, angle, fb);
    }
    auto end = std::chrono::steady_clock::now();

    double totalMs = std::chrono::duration<double, std::milli>(end - start).count();
    return totalMs / static_cast<double>(framesCount);
}

int main()
{
    const int width = 1280;
    const int height = 720;
    const int framesCount = 50;
    const unsigned int maxThreads = std::max(1u, std::thread::hardware_concurrency());

    std::vector<Molecule> presets = MoleculeFactory::createAllPresets();
    SceneBuilder builder;

    const Molecule& methane = presets[0];
    const Molecule& caffeine = presets[5];

    const std::vector<int> approxLevels = { 8, 16, 24, 32, 48, 64, 80, 96, 112, 128 };

    std::cout << "Resolution: " << width << "x" << height
              << ", Frames per point: " << framesCount
              << ", Threads: 1 vs " << maxThreads << "\n\n";

    std::cout << "=== Caffeine (C8H10N4O2) ===\n";
    std::cout << std::left
              << std::setw(6)  << "N"
              << std::setw(12) << "Triangles"
              << std::setw(16) << "1 thread (ms)"
              << std::setw(18) << "Multi (ms)"
              << std::setw(10) << "Speedup" << "\n";

    for (int n : approxLevels)
    {
        Scene scene = builder.buildMoleculeScene(caffeine, n);
        Camera cam;
        cam.fitToBoundingRadius(scene.getBoundingRadius());

        size_t tris = countTotalTriangles(scene);
        double tSingle = measureFrameTimeMs(scene, cam, 1, width, height, framesCount);
        double tMulti = measureFrameTimeMs(scene, cam, maxThreads, width, height, framesCount);
        double speedup = (tMulti > 1e-6) ? (tSingle / tMulti) : 0.0;

        std::cout << std::left << std::fixed << std::setprecision(2)
                  << std::setw(6)  << n
                  << std::setw(12) << tris
                  << std::setw(16) << tSingle
                  << std::setw(18) << tMulti
                  << std::setw(10) << speedup << "\n";
    }

    std::cout << "\n=== Methane (CH4) ===\n";
    std::cout << std::left
              << std::setw(6)  << "N"
              << std::setw(12) << "Triangles"
              << std::setw(16) << "1 thread (ms)"
              << std::setw(18) << "Multi (ms)"
              << std::setw(10) << "Speedup" << "\n";

    for (int n : approxLevels)
    {
        Scene scene = builder.buildMoleculeScene(methane, n);
        Camera cam;
        cam.fitToBoundingRadius(scene.getBoundingRadius());

        size_t tris = countTotalTriangles(scene);
        double tSingle = measureFrameTimeMs(scene, cam, 1, width, height, framesCount);
        double tMulti = measureFrameTimeMs(scene, cam, maxThreads, width, height, framesCount);
        double speedup = (tMulti > 1e-6) ? (tSingle / tMulti) : 0.0;

        std::cout << std::left << std::fixed << std::setprecision(2)
                  << std::setw(6)  << n
                  << std::setw(12) << tris
                  << std::setw(16) << tSingle
                  << std::setw(18) << tMulti
                  << std::setw(10) << speedup << "\n";
    }

    return 0;
}