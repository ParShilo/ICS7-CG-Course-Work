#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP

#include <QMainWindow>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include "RenderWidget.hpp"
#include "../domain/MoleculeFactory.hpp"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    RenderWidget* m_renderWidget;
    QComboBox* m_moleculeCombo;
    QSlider* m_approxSlider;
    QLabel* m_approxValueLabel;
    std::vector<Molecule> m_molecules;

public:
    explicit MainWindow(QWidget* parent = nullptr)
        : QMainWindow(parent)
    {
        setWindowTitle("Визуализация трёхмерных молекулярных моделей");
        resize(1080, 740);

        m_molecules = MoleculeFactory::createAllPresets();

        QWidget* centralWidget = new QWidget(this);
        QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

        m_renderWidget = new RenderWidget(this);
        mainLayout->addWidget(m_renderWidget, 1);

        QGroupBox* controlPanel = new QGroupBox("Параметры визуализации", this);
        controlPanel->setFixedWidth(300);
        QVBoxLayout* panelLayout = new QVBoxLayout(controlPanel);

        // Выбор молекулярного соединения из предустановленного списка
        QLabel* molLabel = new QLabel("Химическое соединение:", controlPanel);
        m_moleculeCombo = new QComboBox(controlPanel);
        for (const auto& mol : m_molecules)
        {
            m_moleculeCombo->addItem(QString::fromStdString(mol.getName()));
        }

        m_approxValueLabel = new QLabel("Степень аппроксимации (N): 18", controlPanel);

        m_approxSlider = new QSlider(Qt::Horizontal, controlPanel);
        m_approxSlider->setRange(4, 128);
        m_approxSlider->setSingleStep(1);
        m_approxSlider->setPageStep(8);
        m_approxSlider->setValue(18);
        m_approxSlider->setTickPosition(QSlider::TicksBelow);
        m_approxSlider->setTickInterval(16);

        QHBoxLayout* sliderBoundsLayout = new QHBoxLayout();
        QLabel* minLabel = new QLabel("4", controlPanel);
        QLabel* maxLabel = new QLabel("128", controlPanel);
        sliderBoundsLayout->addWidget(minLabel);
        sliderBoundsLayout->addStretch(1);
        sliderBoundsLayout->addWidget(maxLabel);

        panelLayout->addWidget(molLabel);
        panelLayout->addWidget(m_moleculeCombo);
        panelLayout->addSpacing(18);
        panelLayout->addWidget(m_approxValueLabel);
        panelLayout->addWidget(m_approxSlider);
        panelLayout->addLayout(sliderBoundsLayout);
        panelLayout->addStretch(1);

        mainLayout->addWidget(controlPanel);
        setCentralWidget(centralWidget);

        connect(
            m_moleculeCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &MainWindow::onParametersChanged
        );
        connect(
            m_approxSlider,
            QOverload<int>::of(&QSlider::valueChanged),
            this,
            &MainWindow::onParametersChanged
        );

        onParametersChanged();
    }

private slots:
    void onParametersChanged()
    {
        int molIdx = m_moleculeCombo->currentIndex();
        int approxLevel = m_approxSlider->value();

        m_approxValueLabel->setText(
            QString("Степень аппроксимации (N): %1").arg(approxLevel)
        );

        if (molIdx >= 0 && static_cast<size_t>(molIdx) < m_molecules.size())
        {
            m_renderWidget->loadMolecule(m_molecules[molIdx], approxLevel);
        }
    }
};

#endif // MAIN_WINDOW_HPP