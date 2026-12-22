#include "Storage.h"
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "Light.h"
#include "Curtain.h"
#include "Thermostat.h"

namespace {
    // "a|b|c" → {"a", "b", "c"}
    std::vector<std::string> split(const std::string& text, char delimiter) {
        std::vector<std::string> parts;
        std::string part;
        std::istringstream stream(text);
        while (std::getline(stream, part, delimiter)) {
            parts.push_back(part);
        }
        return parts;
    }
}

bool Storage::loadOwnerName(std::string& name, const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    if (!std::getline(in, line)) {
        return false;
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    if (line.empty()) {
        return false;
    }

    name = line;
    return true;
}

bool Storage::saveOwnerName(const std::string& name, const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        return false;
    }
    out << name << "\n";
    return true;
}

bool Storage::saveHome(const SmartHome& home, const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        return false;
    }

    out << std::fixed << std::setprecision(1);
    out << "TIME|" << home.getCurrentTime().toString() << "\n";

    for (const auto& d : home.getDevices()) {
        if (const Light* light = dynamic_cast<const Light*>(d.get())) {
            out << "LIGHT|" << light->getName() << "|" << light->getRoom() << "|"
                << (light->isOn() ? 1 : 0) << "|"
                << (light->hasSchedule() ? 1 : 0) << "|"
                << light->getOnTime().toString() << "|"
                << light->getOffTime().toString() << "\n";
        } else if (const Curtain* curtain = dynamic_cast<const Curtain*>(d.get())) {
            out << "CURTAIN|" << curtain->getName() << "|" << curtain->getRoom() << "|"
                << (curtain->isOn() ? 1 : 0) << "|"
                << (curtain->hasSchedule() ? 1 : 0) << "|"
                << curtain->getOpenTime().toString() << "|"
                << curtain->getCloseTime().toString() << "\n";
        } else if (const Thermostat* thermostat = dynamic_cast<const Thermostat*>(d.get())) {
            out << "THERMOSTAT|" << thermostat->getName() << "|" << thermostat->getRoom() << "|"
                << (thermostat->isOn() ? 1 : 0) << "|"
                << thermostat->getCurrentTemp() << "|"
                << thermostat->getTargetTemp() << "\n";
        }
    }
    return out.good();
}

bool Storage::loadHome(SmartHome& home, const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return false;                      

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> f = split(line, '|');

        try {
            if (f[0] == "TIME" && f.size() == 2) {
                Time t;
                if (Time::tryParse(f[1], t)) {
                    home.setCurrentTime(t);
                }
            } else if (f[0] == "LIGHT" && f.size() == 7) {
                auto light = std::make_unique<Light>(f[1], f[2], f[3] == "1");
                Time onTime;
                Time offTime;
                if (f[4] == "1" && Time::tryParse(f[5], onTime)
                    && Time::tryParse(f[6], offTime)) {
                    light->setSchedule(onTime, offTime);
                }
                home.addDevice(std::move(light));
            } else if (f[0] == "CURTAIN" && f.size() == 7) {
                auto curtain = std::make_unique<Curtain>(f[1], f[2], f[3] == "1");
                Time openTime;
                Time closeTime;
                if (f[4] == "1" && Time::tryParse(f[5], openTime)
                    && Time::tryParse(f[6], closeTime)) {
                    curtain->setSchedule(openTime, closeTime);
                }
                home.addDevice(std::move(curtain));
            } else if (f[0] == "THERMOSTAT" && f.size() == 6) {
                double current = std::stod(f[4]);
                double target = std::stod(f[5]);
                auto thermostat = std::make_unique<Thermostat>(f[1], f[2], current, f[3] == "1");
                thermostat->setTargetTemperature(target);
                home.addDevice(std::move(thermostat));
            }
           
        } catch (const std::exception&) {
           
        }
    }
    return true;
}