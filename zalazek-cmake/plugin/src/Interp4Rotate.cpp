//
// Created by cinek on 3.11.2026.
//
#include <iostream>
#include "../inc/Interp4Rotate.h"
#include "Scene.hh"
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

    // Przykładowy krok pętli obrotu (z uwzględnieniem prędkości kątowej i czasu kroku)
    {
        std::lock_guard<std::mutex> objLock(obj->GetGuard()); // lub obj->LockAccess() / UnlockAccess()
        if (_Axis == "OX") {
            obj->Mod_OX(_Angle);
        } else if (_Axis == "OY") {
            obj->Mod_OY(_Angle);
        } else if (_Axis == "OZ") {
            obj->Mod_OZ(_Angle);
        } else {
            std::cerr << "Błąd wykonania Rotate: niepoprawna oś obrotu: " << _Axis << std::endl;
            return false;
        }
    }

    // Bezpieczne wypisanie stanu na ekran przez ComChannel
    Channel.Send("Rotate " + _ObjectName + " oś " + _Axis);

    return true;
}