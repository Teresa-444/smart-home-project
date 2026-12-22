#pragma once
#include "Device.h"
#include "Time.h"

class Light : public Device {
private:
    Time onTime;
    Time offTime;
    bool isScheduled;

public:
    Light(const std::string& n, const std::string& r, bool o = false);
    
    void setSchedule(const Time& onT, const Time& offT);
    void clearSchedule();
    bool hasSchedule() const;

    Time getOnTime() const;
    Time getOffTime() const;

     std::string getStatusText() const override;
     void update(const Time& now) override;
};