#pragma once

#include <string>


class Time {
    private:
    int hours;
    int minutes;
   
public:
    Time(int h=0, int m=0);
    int getHour() const;
    int getMinute() const;
    static bool isValid(int h, int m);
    static bool tryParse(const std::string& text, Time& result);
    std::string toString() const;
    void addMinutes(int minutesToAdd);
    bool operator==(const Time& other) const;
};