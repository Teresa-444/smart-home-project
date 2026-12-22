#include <iostream>
#include <string>
#include "SmartHome.h"
#include "Menu.h"
#include "Storage.h"

int main() {
    std::string ownerName;

    if (!Storage::loadOwnerName(ownerName)) {
        while (true) {
            std::cout << "Welcome! What is your name? ";
            if (!std::getline(std::cin, ownerName)) {
                return 0;
            }
            if (ownerName.find_first_not_of(" \t\r") != std::string::npos) {
                break;
            }
        }
        if (!Storage::saveOwnerName(ownerName)) {
            std::cout << "(Could not save your name to user.txt)\n";
        }
    }

    std::cout << "Hello, " << ownerName << "!\n";

    SmartHome home(ownerName);
    if (Storage::loadHome(home)) {
        std::cout << "Your saved home was loaded.\n";
    }

    Menu menu(home);
    menu.run();

    if (!Storage::saveHome(home)) {
        std::cout << "(Could not save your home to home.txt)\n";
    }
    return 0;
}