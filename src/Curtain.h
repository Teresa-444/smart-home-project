#pragma once    
#include "Device.h"
#include "Time.h"

class Curtain : public Device {
private:
    Time openTime;
    Time closeTime;
    bool isScheduled;   

public:
    Curtain(const std::string& n, const std::string& r, bool o = false);
    
    void open();
    void close();
    
    void setSchedule(const Time& openT, const Time& closeT);
    void clearSchedule();
    bool hasSchedule() const;

    Time getOpenTime() const;
    Time getCloseTime() const;

    std::string getStatusText() const override;
    void update(const Time& now) override;
};