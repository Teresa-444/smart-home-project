#include "Time.h"
#include <string>
#include <stdexcept>

Time::Time(int h, int m) : hours(h), minutes(m) {
    if (!isValid(h, m)) {
        throw std::invalid_argument("Invalid time");
    }
}

int Time::getHour() const {
    return hours;
}

int Time::getMinute() const {
    return minutes;
}   

bool Time::isValid(int h, int m) {
    return (h >= 0 && h < 24) && (m >= 0 && m < 60);
}

bool Time::tryParse(const std::string& text, Time& result) {
    std::size_t colon = text.find(':');
    if (colon == std::string::npos) {
        return false;
    }
    try {
        std::string hourText = text.substr(0, colon);
        std::string minuteText = text.substr(colon + 1);
        std::size_t posH = 0;
        std::size_t posM = 0;
        int h = std::stoi(hourText, &posH);
        int m = std::stoi(minuteText, &posM);
        if (posH != hourText.size() || posM != minuteText.size()) {
            return false;
        }
        if (!isValid(h, m)) {
            return false;
        }
        result = Time(h, m);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

std::string Time::toString() const {
    std::string hourStr = (hours < 10) ? "0" + std::to_string(hours) : std::to_string(hours);
    std::string minuteStr = (minutes < 10) ? "0" + std::to_string(minutes) : std::to_string(minutes);
    return hourStr + ":" + minuteStr;
}   

void Time::addMinutes(int minutesToAdd) {
    int totalMinutes = hours * 60 + minutes + minutesToAdd;
    totalMinutes %= 1440; 
    if (totalMinutes < 0) {
        totalMinutes += 1440; 
    }
    hours = totalMinutes / 60;
    minutes = totalMinutes % 60;
}

bool Time::operator==(const Time& other) const {
    return (hours == other.hours) && (minutes == other.minutes);
}

