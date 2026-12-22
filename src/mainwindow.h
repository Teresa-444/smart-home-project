#pragma once
#include <QMainWindow>
#include <QString>
#include "SmartHome.h"

class QLabel;
class QPushButton;
class QComboBox;
class QGridLayout;
class QTimer;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void buildUi();
    void refresh();
    void rebuildCards();
    QWidget* makeCard(Device* device);
    void applyChange();
    void saveState();
    void advance(int minutes);
    void toggleAuto();
    void addDeviceDialog();
    void editSchedule(const QString& name);
    void removeByName(const QString& name);

    SmartHome home;
    QString homeFile;
    QString userFile;
    QString lastSignature = QStringLiteral("<init>");

    QLabel* titleLabel = nullptr;
    QLabel* clockLabel = nullptr;
    QLabel* infoLabel = nullptr;
    QPushButton* autoButton = nullptr;
    QComboBox* speedBox = nullptr;
    QGridLayout* grid = nullptr;
    QTimer* timer = nullptr;
};