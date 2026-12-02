//
// Created by cinek on 3.11.2026.
//
#include <iostream>
#include <thread>
#include <chrono>
#include <sstream>
#include "../inc/Interp4Rotate.h"
#include "Scene.hh"
#include "ComChannel.hh"
using std::cout;
using std::endl;

extern "C" {
    AbstractInterp4Command* CreateCmdInterp(void);
}

AbstractInterp4Command* CreateCmdInterp(void)
{
    return new Interp4Rotate;
}

Interp4Rotate::Interp4Rotate()
{

}

void Interp4Rotate::PrintSyntax() const
{
    cout << "   Rotate  NazwaObiektu    prędkość kątowa[deg/s] Kąt[deg] " << endl;
}

bool Interp4Rotate::ReadParams(std::istream& Strm_CmdsList) {
    Strm_CmdsList >> _ObjectName >> _Axis >> _RotationSpeed >> _Angle; // Wczytaj nazwę obiektu, oś, kąt i prędkość obrotu
    return true;
}

void Interp4Rotate::PrintCmd() const {
    std::cout << "Rotate  -- obróć " << _ObjectName << " w okół osi " << _Axis << " stopni z prędkością " << _RotationSpeed << " deg/s" << " o " << _Angle << " deg" << std::endl;
}

bool Interp4Rotate::ExecCmd(Scene& Scn, ComChannel& Channel) {
    std::shared_ptr<GeomObject> obj = Scn.FindGeomObj(_ObjectName);
    if (obj == nullptr) {
        std::cerr << "Błąd wykonania Rotate: obiekt " << _ObjectName << " nie istnieje!" << std::endl;
        return false;
    }
    if (_RotationSpeed == 0) {
        std::cerr << "Błąd wykonania Rotate: prędkość obrotu nie może wynosić 0!" << std::endl;
        return false;
    }
    if (_Angle < 0) {
        std::cerr << "Błąd wykonania Rotate: kąt obrotu nie może być ujemny!" << std::endl;
        return false;
    }
    float totalTime_s = std::abs(_Angle / _RotationSpeed); // Czas całkowity obrotu w sekundach
    int steps = std::max(1, static_cast<int>(totalTime_s * 1)); // Liczba kroków (przyjmujemy 3 kroki na sekundę)
    int stepTime_ms = static_cast<int>((totalTime_s * 500.0) / steps); // Czas trwania każdego kroku w milisekundach
    float direction = (_Angle > 0) ? 1.0f : -1.0f; // Kierunek obrotu: +1 dla obrotu w prawo, -1 dla obrotu w lewo
    float stepAngle = (_Angle / steps) * direction; // Kąt obrotu
    // Przykładowy krok pętli obrotu (z uwzględnieniem prędkości kątowej i czasu kroku)
    int AxisFlag = 0; // Flaga określająca, która oś jest obracana

    for (int i = 0; i < steps; ++i) {
        std::ostringstream oss;
        {
        std::lock_guard<std::mutex> objLock(obj->GetGuard()); // Zabezpieczenie dostępu do obiektu w każdym kroku

        if (_Axis == "OX") {
            obj->Mod_OX(stepAngle);
        } else if (_Axis == "OY") {
            obj->Mod_OY(stepAngle);
        } else if (_Axis == "OZ") {
            obj->Mod_OZ(stepAngle);
        } else {
            std::cerr << "Błąd wykonania Rotate: niepoprawna oś obrotu: " << _Axis << std::endl;
            return false;
        }
        oss << "Rotate " << _ObjectName << " oś " << _Axis << " krok " << (i + 1) << "/" << steps;
        }
        Channel.Send(oss.str());
        std::this_thread::sleep_for(std::chrono::milliseconds(stepTime_ms));
    }

    // Bezpieczne wypisanie stanu na ekran przez ComChannel

    return true;
}