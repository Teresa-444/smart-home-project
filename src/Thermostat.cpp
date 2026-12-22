#include "Thermostat.h"
#include <sstream>
#include <iomanip>

Thermostat::Thermostat(const std::string& n, const std::string& r, double startTemp, bool o)
    : Device(n, r, o),
      currentTemperature(startTemp),
      targetTemperature(startTemp),
      mode(Mode::IDLE) {}

bool Thermostat::setTargetTemperature(double temp) {
    if (temp < MIN_TEMP || temp > MAX_TEMP) {
        return false;
    }
    targetTemperature = temp;
    return true;
}

double Thermostat::getCurrentTemp() const {
    return currentTemperature;
}

double Thermostat::getTargetTemp() const {
    return targetTemperature;
}

Thermostat::Mode Thermostat::getMode() const {
    return mode;
}

std::string Thermostat::modeToString() const {
    switch (mode) {
        case Mode::IDLE:    return "IDLE";
        case Mode::HEATING: return "HEATING";
        case Mode::COOLING: return "COOLING";
    }
    return "UNKNOWN";
}

void Thermostat::update(const Time& /*now*/) {
    if (!isOn()) {
        mode = Mode::IDLE;
        return;
    }
    if (currentTemperature < targetTemperature - TOLERANCE) {
        mode = Mode::HEATING;
        currentTemperature += STEP;
    } else if (currentTemperature > targetTemperature + TOLERANCE) {
        mode = Mode::COOLING;
        currentTemperature -= STEP;
    } else {
        mode = Mode::IDLE;
    }
}

std::string Thermostat::getStatusText() const {
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << "Thermostat \"" << getName() << "\" (" << getRoom() << "): "
        << (isOn() ? "ON" : "OFF") << ", "
        << currentTemperature << "C -> " << targetTemperature << "C, "
        << modeToString();
    return out.str();
}