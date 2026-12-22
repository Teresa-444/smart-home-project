#include "SmartHome.h"

SmartHome::SmartHome(const std::string& owner, const Time& start)
    : ownerName(owner), currentTime(start) {}

bool SmartHome::addDevice(std::unique_ptr<Device> device) {
    if (!device) {
        return false;
    }
    if (findDevice(device->getName()) != nullptr) {
        return false;
    }
    devices.push_back(std::move(device));
    return true;
}

bool SmartHome::removeDevice(const std::string& deviceName) {
    for (auto it = devices.begin(); it != devices.end(); ++it) {
        if ((*it)->getName() == deviceName) {
            devices.erase(it);
            return true;
        }
    }
    return false;
}

Device* SmartHome::findDevice(const std::string& deviceName) const {
    for (const auto& d : devices) {
        if (d->getName() == deviceName) {
            return d.get();
        }
    }
    return nullptr;
}

const std::vector<std::unique_ptr<Device>>& SmartHome::getDevices() const {
    return devices;
}

void SmartHome::tick(int minutes) {
    for (int i = 0; i < minutes; i++) {
        currentTime.addMinutes(1);
        for (auto& d : devices) {
            d->update(currentTime);
        }
    }
}

Time SmartHome::getCurrentTime() const {
    return currentTime;
}

void SmartHome::setCurrentTime(const Time& newTime) {
    currentTime = newTime;
}

const std::string& SmartHome::getOwnerName() const {
    return ownerName;
}

void SmartHome::setOwnerName(const std::string& newName) {
    ownerName = newName;
}

std::string SmartHome::getStatusReport() const {
    std::string report = "Time: " + currentTime.toString() + "\n";
    for (const auto& d : devices) {
        report += d->getStatusText() + "\n";
    }
    return report;
}