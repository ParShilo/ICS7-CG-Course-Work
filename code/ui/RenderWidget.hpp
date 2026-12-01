#ifndef RENDER_WIDGET_HPP
#define RENDER_WIDGET_HPP

#include <QWidget>
#include <QImage>
#include <QPainter>
#include <QTimer>
#include "../domain/Molecule.hpp"
#include "../geometry/SceneBuilder.hpp"
#include "../renderer/Camera.hpp"
#include "../renderer/FrameBuffer.hpp"
#include "../renderer/SoftwareRenderer.hpp"

class RenderWidget : public QWidget
{
    Q_OBJECT

private:
    QImage m_image;
    FrameBuffer m_frameBuffer;
    SoftwareRenderer m_renderer;
    SceneBuilder m_sceneBuilder;
    Scene m_currentScene;
    Camera m_camera;
    QTimer m_rotationTimer;
    float m_rotationAngle;

public:
    explicit RenderWidget(unsigned int numThreads = std::thread::hardware_concurrency(), QWidget* parent = nullptr) : QWidget(parent), m_renderer(numThreads), m_rotationAngle(0.0f)
    {
        setMinimumSize(640, 480);

        connect(&m_rotationTimer, &QTimer::timeout, this, &RenderWidget::onTimerTick);
        m_rotationTimer.start(16);
    }

    void loadMolecule(const Molecule& molecule, int approxLevel)
    {
        m_currentScene = m_sceneBuilder.buildMoleculeScene(molecule, approxLevel);
        m_camera.fitToBoundingRadius(m_currentScene.getBoundingRadius());
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        Q_UNUSED(event);

        int w = width();
        int h = height();
        if (w <= 0 || h <= 0)
        {
            return;
        }

        if (m_image.width() != w || m_image.height() != h)
        {
            m_image = QImage(w, h, QImage::Format_ARGB32);
        }

        uint32_t* rawPixels = reinterpret_cast<uint32_t*>(m_image.bits());
        m_frameBuffer.attach(w, h, rawPixels);

        m_renderer.renderScene(m_currentScene, m_camera, m_rotationAngle, m_frameBuffer);

        QPainter painter(this);
        painter.drawImage(0, 0, m_image);
    }

private slots:
    void onTimerTick()
    {
        m_rotationAngle += 0.015f;
        if (m_rotationAngle > 6.2831853f)
        {
            m_rotationAngle -= 6.2831853f;
        }
        update();
    }
};

#endif // RENDER_WIDGET_HPP