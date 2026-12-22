#include "Light.h"

Light::Light(const std::string& n, const std::string& r, bool o)
    : Device(n, r, o), isScheduled(false) {}

void Light::setSchedule(const Time& onT, const Time& offT) {
    onTime = onT;
    offTime = offT;
    isScheduled = true;
}

void Light::clearSchedule() {
    isScheduled = false;
}

bool Light::hasSchedule() const {
    return isScheduled;
}

Time Light::getOnTime() const {
    return onTime;
}

Time Light::getOffTime() const {
    return offTime;
}

void Light::update(const Time& now) {
    if (!isScheduled) {
        return;
    }
    if (now == onTime) {
        turnOn();
    }
    if (now == offTime) {
        turnOff();
    }
}

std::string Light::getStatusText() const {
    std::string text = std::string("Light \"") + getName() + "\" (" + getRoom() + "): ";
    text += (isOn() ? "ON" : "OFF");
    if (isScheduled) {
        text += ", schedule " + onTime.toString() + " - " + offTime.toString();
    } else {
        text += ", no schedule";
    }
    return text;
}