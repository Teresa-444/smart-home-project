#pragma once
#include "Device.h"
#include "Time.h"
#include <string>

class Thermostat : public Device {
public:
    enum class Mode { IDLE, HEATING, COOLING };

    static constexpr double MIN_TEMP = 10.0;
    static constexpr double MAX_TEMP = 35.0;

private:
    double currentTemperature;
    double targetTemperature;
    Mode mode;

    static constexpr double STEP = 0.1;
    static constexpr double TOLERANCE = 0.05;

    std::string modeToString() const;

public:
    Thermostat(const std::string& n, const std::string& r, double startTemp = 22.0, bool o = true);

    bool setTargetTemperature(double temp);
    double getCurrentTemp() const;
    double getTargetTemp() const;
    Mode getMode() const;

    std::string getStatusText() const override;
    void update(const Time& now) override;
};