#pragma once
#include <string>
#include "Time.h"

class Device{
private:
    const std::string name;
    const std::string room;
    bool on;

public:
    Device(const std::string& n, const std::string& r, bool o = false);
    
    virtual ~Device() = default;

    const std::string& getName() const;
    const std::string& getRoom() const;
    bool isOn() const;
    void turnOn();
    void turnOff();
    virtual std::string getStatusText() const = 0;
    virtual void update(const Time& now) = 0;
};