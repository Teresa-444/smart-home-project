#include "Curtain.h"

Curtain::Curtain(const std::string& n, const std::string& r, bool o)
    : Device(n, r, o), isScheduled(false) {}

void Curtain::open() {
    turnOn();
}

void Curtain::close() {
    turnOff();
}   

void Curtain::setSchedule(const Time& openT, const Time& closeT) {
    openTime = openT;
    closeTime = closeT;
    isScheduled = true;
}

void Curtain::clearSchedule() {
    isScheduled = false;
}

bool Curtain::hasSchedule() const {
    return isScheduled;
}

Time Curtain::getOpenTime() const {
    return openTime;
}

Time Curtain::getCloseTime() const {
    return closeTime;
}

void Curtain::update(const Time& now) {
    if (!isScheduled) {
        return;
    }
    if (now == openTime) {
        open();
    }
    if (now == closeTime) {
        close();
    }
}

std::string Curtain::getStatusText() const {
    std::string text = std::string("Curtain \"") + getName() + "\" (" + getRoom() + "): ";
    text += (isOn() ? "OPEN" : "CLOSED");
    if (isScheduled) {
        text += ", schedule " + openTime.toString() + " - " + closeTime.toString();
    } else {
        text += ", no schedule";
    }
    return text;
}