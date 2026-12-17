//
// Created by cinek on 3.11.2026.
//

#include <iostream>
#include "../inc/Set4LibInterface.h"
#include <memory>

using namespace std;

//Destruktor
Set4LibInterface::~Set4LibInterface()
{
    _LibCollection.clear();
}

// Dodawanie wtyczki
bool Set4LibInterface::AddPlugin(const string& CmdName, const string& LibName)
{
    std::shared_ptr<LibInterface> pLib = make_shared<LibInterface>();
    if (!pLib->Init(LibName)) {
        return false;
    }
    // Wstawienie do mapy
    _LibCollection[CmdName] = pLib;
    return true;
}

shared_ptr<LibInterface> Set4LibInterface::FindPlugin(const string& CmdName) const
{
    // Szuka klucz w mapie
    std::map<std::string, std::shared_ptr<LibInterface>>::const_iterator it = _LibCollection.find(CmdName);
    if (it == _LibCollection.end()) {
        return nullptr;
    }
    return it->second;
}

int Set4LibInterface::AddAllPlugins()
{
    if (!AddPlugin("Move",   "libInterp4Move.so")) {
        return 1;
    }
    if (!AddPlugin("Set",    "libInterp4Set.so")) {
        return 1;
    }
    if (!AddPlugin("Rotate", "libInterp4Rotate.so")) {
        return 1;
    }
    if (!AddPlugin("Pause",  "libInterp4Pause.so")) {
        return 1;
    }
    return 0;
}

void Set4LibInterface::PrintCommands() const
{
    std::map<std::string, std::shared_ptr<LibInterface>>::const_iterator it;

    for (it = _LibCollection.begin(); it != _LibCollection.end(); ++it) {
        if (it->first == "Move") {
            std::cout << "Wtyczka Move: <NazwaObiektu> <Szybkosc [m/s]> <Dlugosc Drogi [m]>" << std::endl;
        } else if (it->first == "Set") {
            std::cout << "Wtyczka Set: <NazwaObiektu> <X> <Y> <Z> <kat OX> <kat OY> <kat OZ>" << std::endl;
        } else if (it->first == "Rotate") {
            std::cout << "Wtyczka Rotate: <NazwaObiektu> <Oś obrotu [OX/OY/OZ]> <prędkość kątowa [deg/s]> <Kąt [deg]>" << std::endl;
        } else if (it->first == "Pause") {
            std::cout << "Wtyczka Pause: <CzasPauzy [ms]>" << std::endl;
        }
    }
}