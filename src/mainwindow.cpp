#include "mainwindow.h"

#include <memory>

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QStandardPaths>
#include <QTime>
#include <QTimeEdit>
#include <QTimer>
#include <QVBoxLayout>

#include "Curtain.h"
#include "Light.h"
#include "Storage.h"
#include "Thermostat.h"

namespace {

const char* const kStyle = R"CSS(
QMainWindow, QWidget#root { background: #0b0d12; }
QWidget { color: #e8eaf0; font-size: 14px; }
QDialog, QMessageBox, QInputDialog { background: #12151c; }

QLabel#title { font-size: 30px; font-weight: 700; color: #ffffff; }
QLabel#clock { font-size: 38px; font-weight: 600; color: #ffffff; }
QLabel#info { color: #8b91a1; }
QLabel#icon { font-size: 30px; }
QLabel#cardName { font-size: 17px; font-weight: 600; }
QLabel#cardRoom { color: #8b91a1; font-size: 12px; }
QLabel#bigState { font-size: 32px; font-weight: 700; color: #ffffff; }
QLabel#sub { color: #a4abbb; font-size: 13px; }

QScrollArea { background: transparent; border: none; }
QScrollArea > QWidget > QWidget { background: transparent; }
QWidget#cardsHost { background: transparent; }

QFrame#lightCard, QFrame#curtainCard, QFrame#thermoCard {
    border-radius: 24px; border: 1px solid #222838;
}
QFrame#lightCard {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #3b2f14, stop:1 #14161d);
}
QFrame#curtainCard {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #15305a, stop:1 #14161d);
}
QFrame#thermoCard {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #35235c, stop:1 #14161d);
}

QPushButton {
    background: #1b1f2a; border: 1px solid #2a3040; border-radius: 14px;
    padding: 8px 14px; color: #e8eaf0;
}
QPushButton:hover { background: #262c3b; }
QPushButton#primary { background: #6c5ce7; border: none; color: #ffffff; font-weight: 600; }
QPushButton#primary:hover { background: #7d6ff0; }
QPushButton#power, QPushButton#powerOn {
    border-radius: 22px; min-width: 44px; max-width: 44px;
    min-height: 44px; max-height: 44px; padding: 0; font-size: 20px;
}
QPushButton#powerOn { background: #f5b942; border: none; color: #1a1305; }
QPushButton#round {
    border-radius: 18px; min-width: 36px; max-width: 36px;
    min-height: 36px; max-height: 36px; padding: 0; font-size: 20px;
}
QPushButton#close { background: transparent; border: none; color: #6b7280; padding: 2px 8px; }
QPushButton#close:hover { color: #ff6b6b; }

QLineEdit, QComboBox, QTimeEdit, QDoubleSpinBox {
    background: #1b1f2a; border: 1px solid #2a3040; border-radius: 8px;
    padding: 6px 8px; color: #e8eaf0;
}
QComboBox QAbstractItemView {
    background: #1b1f2a; color: #e8eaf0; selection-background-color: #6c5ce7;
}
)CSS";

QString qs(const std::string& s) { return QString::fromStdString(s); }

QLabel* makeLabel(const QString& text, const char* objectName) {
    auto* label = new QLabel(text);
    label->setObjectName(objectName);
    return label;
}

QString modeText(Thermostat::Mode mode) {
    switch (mode) {
    case Thermostat::Mode::IDLE:    return QStringLiteral("IDLE");
    case Thermostat::Mode::HEATING: return QStringLiteral("HEATING");
    case Thermostat::Mode::COOLING: return QStringLiteral("COOLING");
    }
    return QString();
}

QString scheduleText(const Time& a, const Time& b) {
    return qs(a.toString()) + QStringLiteral(" - ") + qs(b.toString());
}

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), home("Home") {
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    userFile = dataDir + "/user.txt";
    homeFile = dataDir + "/home.txt";

    buildUi();

    std::string owner;
    if (!Storage::loadOwnerName(owner, userFile.toStdString())) {
        bool ok = false;
        const QString text = QInputDialog::getText(this, "Welcome", "What is your name?",
                                                   QLineEdit::Normal, QString(), &ok).trimmed();
        if (ok && !text.isEmpty()) {
            owner = text.toStdString();
            Storage::saveOwnerName(owner, userFile.toStdString());
        } else {
            owner = "Guest";
        }
    }
    home.setOwnerName(owner);
    Storage::loadHome(home, homeFile.toStdString());

    titleLabel->setText("Hello, " + qs(owner) + "!");
    refresh();
}

MainWindow::~MainWindow() {
    saveState();
}

void MainWindow::buildUi() {
    setStyleSheet(kStyle);
    setWindowTitle("Smart Home");
    resize(1100, 720);
    setMinimumSize(820, 560);

    auto* root = new QWidget;
    root->setObjectName("root");
    setCentralWidget(root);

    auto* mainLayout = new QVBoxLayout(root);
    mainLayout->setContentsMargins(32, 28, 32, 24);
    mainLayout->setSpacing(18);

    // ---- header: greeting + clock ----
    auto* header = new QHBoxLayout;
    auto* titles = new QVBoxLayout;
    titles->setSpacing(2);
    titleLabel = makeLabel("Smart Home", "title");
    infoLabel = makeLabel("", "info");
    titles->addWidget(titleLabel);
    titles->addWidget(infoLabel);
    clockLabel = makeLabel("08:00", "clock");
    header->addLayout(titles);
    header->addStretch(1);
    header->addWidget(clockLabel);
    mainLayout->addLayout(header);

    // ---- timer for auto mode ----
    timer = new QTimer(this);
    timer->setInterval(1000);
    connect(timer, &QTimer::timeout, this, [this]() {
        home.tick(1);
        refresh();
    });

    // ---- controls ----
    auto* controls = new QHBoxLayout;
    controls->setSpacing(10);

    auto addStep = [this, controls](const QString& text, int minutes) {
        auto* button = new QPushButton(text);
        button->setCursor(Qt::PointingHandCursor);
        connect(button, &QPushButton::clicked, this, [this, minutes]() { advance(minutes); });
        controls->addWidget(button);
    };
    addStep("+1 min", 1);
    addStep("+10 min", 10);
    addStep("+1 hour", 60);

    autoButton = new QPushButton("Start auto");
    autoButton->setCursor(Qt::PointingHandCursor);
    connect(autoButton, &QPushButton::clicked, this, [this]() { toggleAuto(); });
    controls->addWidget(autoButton);

    speedBox = new QComboBox;
    speedBox->addItem("1 s / min", 1000);
    speedBox->addItem("0.25 s / min", 250);
    speedBox->addItem("0.1 s / min", 100);
    connect(speedBox, &QComboBox::currentIndexChanged, this, [this](int) {
        timer->setInterval(speedBox->currentData().toInt());
    });
    controls->addWidget(speedBox);

    controls->addStretch(1);

    auto* addButton = new QPushButton("+ Add device");
    addButton->setObjectName("primary");
    addButton->setCursor(Qt::PointingHandCursor);
    connect(addButton, &QPushButton::clicked, this, [this]() { addDeviceDialog(); });
    controls->addWidget(addButton);

    mainLayout->addLayout(controls);

    // ---- cards area ----
    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->viewport()->setAutoFillBackground(false);

    auto* cardsHost = new QWidget;
    cardsHost->setObjectName("cardsHost");
    auto* hostLayout = new QVBoxLayout(cardsHost);
    hostLayout->setContentsMargins(0, 0, 0, 0);

    auto* gridWidget = new QWidget;
    grid = new QGridLayout(gridWidget);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(18);
    for (int c = 0; c < 3; ++c) {
        grid->setColumnStretch(c, 1);
    }
    hostLayout->addWidget(gridWidget);
    hostLayout->addStretch(1);

    scroll->setWidget(cardsHost);
    mainLayout->addWidget(scroll, 1);
}

void MainWindow::refresh() {
    clockLabel->setText(qs(home.getCurrentTime().toString()));

    int total = 0;
    int active = 0;
    QString signature;
    for (const auto& d : home.getDevices()) {
        ++total;
        if (d->isOn()) {
            ++active;
        }
        signature += qs(d->getStatusText()) + QLatin1Char('\n');
    }
    infoLabel->setText(QString("%1 devices  |  %2 active").arg(total).arg(active));

    if (signature != lastSignature) {
        lastSignature = signature;
        rebuildCards();
    }
}

void MainWindow::rebuildCards() {
    while (QLayoutItem* item = grid->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->deleteLater();
        }
        delete item;
    }

    const auto& devices = home.getDevices();
    if (devices.empty()) {
        auto* empty = makeLabel("No devices yet.\nPress '+ Add device' to create your first one.", "sub");
        empty->setAlignment(Qt::AlignCenter);
        empty->setMinimumHeight(200);
        grid->addWidget(empty, 0, 0, 1, 3);
        return;
    }

    int index = 0;
    for (const auto& d : devices) {
        QWidget* card = makeCard(d.get());
        card->setMinimumHeight(230);
        grid->addWidget(card, index / 3, index % 3);
        ++index;
    }
}

QWidget* MainWindow::makeCard(Device* dev) {
    const QString name = qs(dev->getName());
    const QString room = qs(dev->getRoom());
    const bool on = dev->isOn();

    auto* light = dynamic_cast<Light*>(dev);
    auto* curtain = dynamic_cast<Curtain*>(dev);
    auto* thermo = dynamic_cast<Thermostat*>(dev);

    QString icon;
    QString bigText;
    QString subText;
    const char* frameName = "lightCard";

    if (light) {
        icon = "💡";
        bigText = on ? "ON" : "OFF";
        subText = light->hasSchedule() ? scheduleText(light->getOnTime(), light->getOffTime())
                                       : QString("No schedule");
    } else if (curtain) {
        frameName = "curtainCard";
        icon = "🪟";
        bigText = on ? "OPEN" : "CLOSED";
        subText = curtain->hasSchedule() ? scheduleText(curtain->getOpenTime(), curtain->getCloseTime())
                                         : QString("No schedule");
    } else if (thermo) {
        frameName = "thermoCard";
        icon = "🌡️";
        bigText = QString::number(thermo->getCurrentTemp(), 'f', 1) + "°";
        if (on) {
            subText = QString("Target %1°  |  %2")
                          .arg(thermo->getTargetTemp(), 0, 'f', 1)
                          .arg(modeText(thermo->getMode()));
        } else {
            subText = QString("Off  |  Target %1°").arg(thermo->getTargetTemp(), 0, 'f', 1);
        }
    }

    auto* card = new QFrame;
    card->setObjectName(frameName);
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(6);

    // ---- top row: icon, name/room, remove ----
    auto* top = new QHBoxLayout;
    auto* titles = new QVBoxLayout;
    titles->setSpacing(0);
    titles->addWidget(makeLabel(name, "cardName"));
    titles->addWidget(makeLabel(room, "cardRoom"));
    auto* closeButton = new QPushButton("✕");
    closeButton->setObjectName("close");
    closeButton->setCursor(Qt::PointingHandCursor);
    connect(closeButton, &QPushButton::clicked, this, [this, name]() { removeByName(name); });
    top->addWidget(makeLabel(icon, "icon"));
    top->addSpacing(8);
    top->addLayout(titles);
    top->addStretch(1);
    top->addWidget(closeButton, 0, Qt::AlignTop);
    layout->addLayout(top);

    layout->addStretch(1);
    layout->addWidget(makeLabel(bigText, "bigState"));
    layout->addWidget(makeLabel(subText, "sub"));

    // ---- bottom row: buttons ----
    auto* bottom = new QHBoxLayout;
    auto* power = new QPushButton("⏻");
    power->setObjectName(on ? "powerOn" : "power");
    power->setCursor(Qt::PointingHandCursor);
    connect(power, &QPushButton::clicked, this, [this, name]() {
        Device* d = home.findDevice(name.toStdString());
        if (d == nullptr) {
            return;
        }
        if (d->isOn()) {
            d->turnOff();
        } else {
            d->turnOn();
        }
        applyChange();
    });
    bottom->addWidget(power);
    bottom->addStretch(1);

    if (thermo) {
        auto adjust = [this, name](double delta) {
            auto* t = dynamic_cast<Thermostat*>(home.findDevice(name.toStdString()));
            if (t == nullptr) {
                return;
            }
            t->setTargetTemperature(t->getTargetTemp() + delta);
            applyChange();
        };
        auto* minus = new QPushButton("-");
        minus->setObjectName("round");
        minus->setCursor(Qt::PointingHandCursor);
        connect(minus, &QPushButton::clicked, this, [adjust]() { adjust(-0.5); });
        auto* plus = new QPushButton("+");
        plus->setObjectName("round");
        plus->setCursor(Qt::PointingHandCursor);
        connect(plus, &QPushButton::clicked, this, [adjust]() { adjust(0.5); });
        bottom->addWidget(minus);
        bottom->addWidget(plus);
    } else {
        auto* scheduleButton = new QPushButton("Schedule");
        scheduleButton->setCursor(Qt::PointingHandCursor);
        connect(scheduleButton, &QPushButton::clicked, this, [this, name]() { editSchedule(name); });
        bottom->addWidget(scheduleButton);
    }
    layout->addLayout(bottom);

    return card;
}

void MainWindow::applyChange() {
    saveState();
    refresh();
}

void MainWindow::saveState() {
    Storage::saveHome(home, homeFile.toStdString());
}

void MainWindow::advance(int minutes) {
    home.tick(minutes);
    refresh();
}

void MainWindow::toggleAuto() {
    if (timer->isActive()) {
        timer->stop();
        autoButton->setText("Start auto");
        saveState();
    } else {
        timer->setInterval(speedBox->currentData().toInt());
        timer->start();
        autoButton->setText("Pause");
    }
}

void MainWindow::removeByName(const QString& name) {
    const auto answer = QMessageBox::question(this, "Remove device",
                                              "Remove \"" + name + "\"?");
    if (answer != QMessageBox::Yes) {
        return;
    }
    home.removeDevice(name.toStdString());
    applyChange();
}

void MainWindow::editSchedule(const QString& name) {
    Device* dev = home.findDevice(name.toStdString());
    if (dev == nullptr) {
        return;
    }
    auto* light = dynamic_cast<Light*>(dev);
    auto* curtain = dynamic_cast<Curtain*>(dev);
    if (!light && !curtain) {
        return;
    }

    const bool has = light ? light->hasSchedule() : curtain->hasSchedule();
    const Time t1 = light ? light->getOnTime() : curtain->getOpenTime();
    const Time t2 = light ? light->getOffTime() : curtain->getCloseTime();

    QDialog dlg(this);
    dlg.setWindowTitle("Schedule - " + name);
    dlg.setMinimumWidth(320);
    auto* form = new QFormLayout(&dlg);

    auto* enable = new QCheckBox("Enable schedule");
    enable->setChecked(has);
    auto* first = new QTimeEdit(QTime(t1.getHour(), t1.getMinute()));
    auto* second = new QTimeEdit(QTime(t2.getHour(), t2.getMinute()));
    first->setDisplayFormat("HH:mm");
    second->setDisplayFormat("HH:mm");

    form->addRow(enable);
    form->addRow(light ? "Turn on at" : "Open at", first);
    form->addRow(light ? "Turn off at" : "Close at", second);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) {
        return;
    }

    const QTime a = first->time();
    const QTime b = second->time();
    const Time ta(a.hour(), a.minute());
    const Time tb(b.hour(), b.minute());

    if (enable->isChecked()) {
        if (light) {
            light->setSchedule(ta, tb);
        } else {
            curtain->setSchedule(ta, tb);
        }
    } else {
        if (light) {
            light->clearSchedule();
        } else {
            curtain->clearSchedule();
        }
    }
    applyChange();
}

void MainWindow::addDeviceDialog() {
    QDialog dlg(this);
    dlg.setWindowTitle("Add device");
    dlg.setMinimumWidth(360);
    auto* form = new QFormLayout(&dlg);

    auto* typeBox = new QComboBox;
    typeBox->addItems({"Light", "Curtain", "Thermostat"});
    auto* nameEdit = new QLineEdit;
    auto* roomEdit = new QLineEdit;

    auto* useSchedule = new QCheckBox("Use a schedule");
    auto* firstTime = new QTimeEdit(QTime(18, 0));
    auto* secondTime = new QTimeEdit(QTime(23, 0));
    firstTime->setDisplayFormat("HH:mm");
    secondTime->setDisplayFormat("HH:mm");

    auto* startTemp = new QDoubleSpinBox;
    startTemp->setRange(-30.0, 50.0);
    startTemp->setDecimals(1);
    startTemp->setValue(22.0);
    auto* targetTemp = new QDoubleSpinBox;
    targetTemp->setRange(Thermostat::MIN_TEMP, Thermostat::MAX_TEMP);
    targetTemp->setDecimals(1);
    targetTemp->setValue(22.0);

    form->addRow("Type", typeBox);
    form->addRow("Name", nameEdit);
    form->addRow("Room", roomEdit);
    form->addRow(useSchedule);
    form->addRow("Turn on / open at", firstTime);
    form->addRow("Turn off / close at", secondTime);
    form->addRow("Current temperature (C)", startTemp);
    form->addRow("Target temperature (C)", targetTemp);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    auto updateFields = [typeBox, useSchedule, firstTime, secondTime, startTemp, targetTemp]() {
        const bool schedulable = (typeBox->currentIndex() != 2);
        useSchedule->setEnabled(schedulable);
        firstTime->setEnabled(schedulable);
        secondTime->setEnabled(schedulable);
        startTemp->setEnabled(!schedulable);
        targetTemp->setEnabled(!schedulable);
    };
    connect(typeBox, &QComboBox::currentIndexChanged, &dlg, [updateFields](int) { updateFields(); });
    updateFields();

    while (true) {
        if (dlg.exec() != QDialog::Accepted) {
            return;
        }

        const QString name = nameEdit->text().trimmed();
        const QString room = roomEdit->text().trimmed();
        QString error;
        if (name.isEmpty() || room.isEmpty()) {
            error = "Name and room cannot be empty.";
        } else if (name.contains(QLatin1Char('|')) || room.contains(QLatin1Char('|'))) {
            error = "The character '|' is not allowed.";
        } else if (home.findDevice(name.toStdString()) != nullptr) {
            error = "A device with this name already exists.";
        }
        if (!error.isEmpty()) {
            QMessageBox::warning(this, "Add device", error);
            continue;
        }

        const std::string n = name.toStdString();
        const std::string r = room.toStdString();
        const QTime a = firstTime->time();
        const QTime b = secondTime->time();
        const Time ta(a.hour(), a.minute());
        const Time tb(b.hour(), b.minute());

        std::unique_ptr<Device> device;
        switch (typeBox->currentIndex()) {
        case 0: {
            auto light = std::make_unique<Light>(n, r);
            if (useSchedule->isChecked()) {
                light->setSchedule(ta, tb);
            }
            device = std::move(light);
            break;
        }
        case 1: {
            auto curtain = std::make_unique<Curtain>(n, r);
            if (useSchedule->isChecked()) {
                curtain->setSchedule(ta, tb);
            }
            device = std::move(curtain);
            break;
        }
        default: {
            auto thermostat = std::make_unique<Thermostat>(n, r, startTemp->value());
            thermostat->setTargetTemperature(targetTemp->value());
            device = std::move(thermostat);
            break;
        }
        }

        home.addDevice(std::move(device));
        applyChange();
        return;
    }
}