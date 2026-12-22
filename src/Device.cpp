#include "Device.h"

Device::Device(const std::string& n, const std::string& r, bool o) : name(n), room(r), on(o) {}

const std::string& Device::getName() const {
    return name;
}

const std::string& Device::getRoom() const {
    return room;
}

bool Device::isOn() const {
    return on;
}

void Device::turnOn() {
    on = true;
}

void Device::turnOff() {
    on = false;
}