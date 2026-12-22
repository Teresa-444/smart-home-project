#pragma once
#include <string>
#include "SmartHome.h"
#include "Time.h"

class Menu {
private:
    SmartHome& home;

    // մենյուի գործողությունները
    void printMenu() const;
    void showStatus() const;
    void advanceTime();
    void addLight();
    void addCurtain();
    void addThermostat();
    void setSchedule();
    void toggleDevice();
    void setThermostatTarget();
    void removeDevice();

    
    Device* chooseDevice() const;

    
    static std::string readLine(const std::string& prompt);
    static std::string readName(const std::string& prompt);
    static int readInt(const std::string& prompt, int minValue, int maxValue);
    static double readDouble(const std::string& prompt, double minValue, double maxValue);
    static Time readTime(const std::string& prompt);
    static bool askYesNo(const std::string& prompt);

public:
    explicit Menu(SmartHome& h);
    void run();
};