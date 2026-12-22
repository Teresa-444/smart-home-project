#include "Menu.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include "Light.h"
#include "Curtain.h"
#include "Thermostat.h"

namespace {
    
    std::string trim(const std::string& s) {
        const char* whitespace = " \t\r\n";
        std::size_t start = s.find_first_not_of(whitespace);
        if (start == std::string::npos) {
            return "";
        }
        std::size_t end = s.find_last_not_of(whitespace);
        return s.substr(start, end - start + 1);
    }
}

Menu::Menu(SmartHome& h) : home(h) {}


std::string Menu::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input closed");
    }
    return trim(line);
}

std::string Menu::readName(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        if (text.empty()) {
            std::cout << "The value cannot be empty.\n";
        } else if (text.find('|') != std::string::npos) {
            std::cout << "The character '|' is not allowed.\n";
        } else {
            return text;
        }
    }
}

int Menu::readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            std::size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos == line.size() && value >= minValue && value <= maxValue) {
                return value;
            }
        } catch (const std::exception&) {
            
        }
        std::cout << "Invalid input. Enter a number from "
                  << minValue << " to " << maxValue << ".\n";
    }
}

double Menu::readDouble(const std::string& prompt, double minValue, double maxValue) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            std::size_t pos = 0;
            double value = std::stod(line, &pos);
            if (pos == line.size() && value >= minValue && value <= maxValue) {
                return value;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Invalid input. Enter a number from "
                  << minValue << " to " << maxValue << ".\n";
    }
}

Time Menu::readTime(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        Time result;
        if (Time::tryParse(line, result)) {
            return result;
        }
        std::cout << "Invalid time. Use HH:MM, for example 18:30.\n";
    }
}

bool Menu::askYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = readLine(prompt);
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        std::cout << "Please answer y or n.\n";
    }
}

Device* Menu::chooseDevice() const {
    if (home.getDevices().empty()) {
        std::cout << "There are no devices yet.\n";
        return nullptr;
    }
    std::cout << "Devices:";
    for (const auto& d : home.getDevices()) {
        std::cout << " [" << d->getName() << "]";
    }
    std::cout << "\n";

    std::string name = readLine("Device name: ");
    Device* device = home.findDevice(name);
    if (device == nullptr) {
        std::cout << "No device with that name.\n";
    }
    return device;
}



void Menu::printMenu() const {
    std::cout << "\n===== Smart Home (time " << home.getCurrentTime().toString() << ") =====\n"
              << "1. Show device status\n"
              << "2. Advance time\n"
              << "3. Add light\n"
              << "4. Add curtain\n"
              << "5. Add thermostat\n"
              << "6. Set / clear schedule (light, curtain)\n"
              << "7. Turn device on/off manually\n"
              << "8. Set thermostat target\n"
              << "9. Remove device\n"
              << "0. Exit\n";
}

void Menu::showStatus() const {
    if (home.getDevices().empty()) {
        std::cout << "Time: " << home.getCurrentTime().toString()
                  << "\nThere are no devices yet.\n";
        return;
    }
    std::cout << home.getStatusReport();
}

void Menu::advanceTime() {
    int minutes = readInt("Advance by how many minutes (1-1440)? ", 1, 1440);
    home.tick(minutes);
    showStatus();
}

void Menu::addLight() {
    std::string name = readName("Light name: ");
    if (home.findDevice(name) != nullptr) {
        std::cout << "A device with this name already exists.\n";
        return;
    }
    std::string room = readName("Room: ");
    auto light = std::make_unique<Light>(name, room);

    if (askYesNo("Set a schedule now? (y/n): ")) {
        Time onTime = readTime("Turn on at (HH:MM): ");
        Time offTime = readTime("Turn off at (HH:MM): ");
        light->setSchedule(onTime, offTime);
    }

    if (home.addDevice(std::move(light))) {
        std::cout << "Light added.\n";
    } else {
        std::cout << "Could not add the light.\n";
    }
}

void Menu::addCurtain() {
    std::string name = readName("Curtain name: ");
    if (home.findDevice(name) != nullptr) {
        std::cout << "A device with this name already exists.\n";
        return;
    }
    std::string room = readName("Room: ");
    auto curtain = std::make_unique<Curtain>(name, room);

    if (askYesNo("Set a schedule now? (y/n): ")) {
        Time openTime = readTime("Open at (HH:MM): ");
        Time closeTime = readTime("Close at (HH:MM): ");
        curtain->setSchedule(openTime, closeTime);
    }

    if (home.addDevice(std::move(curtain))) {
        std::cout << "Curtain added.\n";
    } else {
        std::cout << "Could not add the curtain.\n";
    }
}

void Menu::addThermostat() {
    std::string name = readName("Thermostat name: ");
    if (home.findDevice(name) != nullptr) {
        std::cout << "A device with this name already exists.\n";
        return;
    }
    std::string room = readName("Room: ");
    double startTemp = readDouble("Current room temperature (C): ", -30.0, 50.0);
    auto thermostat = std::make_unique<Thermostat>(name, room, startTemp);

    double target = readDouble("Target temperature (C): ",
                               Thermostat::MIN_TEMP, Thermostat::MAX_TEMP);
    thermostat->setTargetTemperature(target);

    if (home.addDevice(std::move(thermostat))) {
        std::cout << "Thermostat added.\n";
    } else {
        std::cout << "Could not add the thermostat.\n";
    }
}

void Menu::setSchedule() {
    Device* device = chooseDevice();
    if (device == nullptr) {
        return;
    }

    if (Light* light = dynamic_cast<Light*>(device)) {
        int action = readInt("1 = set schedule, 2 = clear schedule: ", 1, 2);
        if (action == 1) {
            Time onTime = readTime("Turn on at (HH:MM): ");
            Time offTime = readTime("Turn off at (HH:MM): ");
            light->setSchedule(onTime, offTime);
            std::cout << "Schedule set.\n";
        } else {
            light->clearSchedule();
            std::cout << "Schedule cleared.\n";
        }
    } else if (Curtain* curtain = dynamic_cast<Curtain*>(device)) {
        int action = readInt("1 = set schedule, 2 = clear schedule: ", 1, 2);
        if (action == 1) {
            Time openTime = readTime("Open at (HH:MM): ");
            Time closeTime = readTime("Close at (HH:MM): ");
            curtain->setSchedule(openTime, closeTime);
            std::cout << "Schedule set.\n";
        } else {
            curtain->clearSchedule();
            std::cout << "Schedule cleared.\n";
        }
    } else {
        std::cout << "This device has no schedule.\n";
    }
}

void Menu::toggleDevice() {
    Device* device = chooseDevice();
    if (device == nullptr) {
        return;
    }
    if (device->isOn()) {
        device->turnOff();
    } else {
        device->turnOn();
    }
    std::cout << device->getStatusText() << "\n";
}

void Menu::setThermostatTarget() {
    Device* device = chooseDevice();
    if (device == nullptr) {
        return;
    }
    Thermostat* thermostat = dynamic_cast<Thermostat*>(device);
    if (thermostat == nullptr) {
        std::cout << "This device is not a thermostat.\n";
        return;
    }
    double target = readDouble("Target temperature (C): ",
                               Thermostat::MIN_TEMP, Thermostat::MAX_TEMP);
    thermostat->setTargetTemperature(target);
    std::cout << thermostat->getStatusText() << "\n";
}

void Menu::removeDevice() {
    Device* device = chooseDevice();
    if (device == nullptr) {
        return;
    }
    std::string name = device->getName();   
    if (home.removeDevice(name)) {
        std::cout << "Device removed.\n";
    } else {
        std::cout << "Could not remove the device.\n";
    }
}



void Menu::run() {
    try {
        while (true) {
            printMenu();
            int choice = readInt("Choose: ", 0, 9);
            switch (choice) {
                case 1: showStatus();          break;
                case 2: advanceTime();         break;
                case 3: addLight();            break;
                case 4: addCurtain();          break;
                case 5: addThermostat();       break;
                case 6: setSchedule();         break;
                case 7: toggleDevice();        break;
                case 8: setThermostatTarget(); break;
                case 9: removeDevice();        break;
                case 0:
                    std::cout << "Goodbye, " << home.getOwnerName() << "!\n";
                    return;
            }
        }
    } catch (const std::runtime_error&) {
        std::cout << "\nInput closed. Exiting.\n";
    }
}