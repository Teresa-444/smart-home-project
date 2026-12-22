#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Device.h"
#include "Time.h"

class SmartHome {
private:
    std::string ownerName;
    Time currentTime;
    std::vector<std::unique_ptr<Device>> devices;

public:
    SmartHome(const std::string& owner, const Time& start = Time(8, 0));

    bool addDevice(std::unique_ptr<Device> device);
    bool removeDevice(const std::string& deviceName);
    Device* findDevice(const std::string& deviceName) const;
    const std::vector<std::unique_ptr<Device>>& getDevices() const;

    void tick(int minutes);
    Time getCurrentTime() const;
    void setCurrentTime(const Time& newTime);

    const std::string& getOwnerName() const;
    void setOwnerName(const std::string& newName);

    std::string getStatusReport() const;
};