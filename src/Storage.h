#pragma once
#include <string>
#include "SmartHome.h"

namespace Storage {
    
    bool loadOwnerName(std::string& name, const std::string& path = "user.txt");
    bool saveOwnerName(const std::string& name, const std::string& path = "user.txt");

    
    bool saveHome(const SmartHome& home, const std::string& path = "home.txt");
    bool loadHome(SmartHome& home, const std::string& path = "home.txt");
}