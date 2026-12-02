#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <sstream>
#include "../inc/Interp4Move.hh"
#include "Scene.hh"
#include "ComChannel.hh"

using std::cout;
using std::endl;
extern "C" {
    AbstractInterp4Command* CreateCmdInterp(void);
}

AbstractInterp4Command* CreateCmdInterp(void) {
    return new Interp4Move();
}

Interp4Move::Interp4Move() {}

void Interp4Move::PrintSyntax() const {
    cout << "   Move  NazwaObiektu  Szybkosc[m/s]  DlugoscDrogi[m]" << endl;
}

bool Interp4Move::ReadParams(std::istream& Strm_CmdsList) {
    Strm_CmdsList >> _ObjectName >> _Speed >> _Distance;
    return !Strm_CmdsList.fail() && _Distance >= 0;
}

void Interp4Move::PrintCmd() const {
    cout << "Move -- przesuń " << _ObjectName << " z prędkością " << _Speed << " m/s o " << _Distance << " m" << endl;
}

bool Interp4Move::ExecCmd(Scene& Scn, ComChannel& Channel) {
    std::shared_ptr<GeomObject> obj = Scn.FindGeomObj(_ObjectName);
    if (obj == nullptr) {
        Channel.Send("Blad: Obiekt '" + _ObjectName + "' nie istnieje na scenie.");
        return false;
    }

    if (_Speed == 0) {
        Channel.Send("Blad: Prędkość dla Move nie może wynosić 0.");
        return false;
    }

    // Czas całkowity ruchu i podział na kroki 
    float totalTime_s = std::abs(_Distance / _Speed);
    // Liczba kroków i czas trwania każdego kroku
    int steps = std::max(1, static_cast<int>(totalTime_s * 1));
    int stepTime_ms = static_cast<int>((totalTime_s * 500.0) / steps);

    // Kierunek ruchu: +1 do przodu, -1 do tyłu
    float direction = (_Speed > 0) ? 1.0f : -1.0f;
    float stepDist = (_Distance / steps) * direction;

    for (int i = 0; i < steps; ++i) {
        std::ostringstream oss; 
        {
        std::lock_guard<std::mutex> objLock(obj->GetGuard()); // Zabezpieczenie dostępu do obiektu w każdym kroku

        _OZ = obj->Get_OZ();
        float rad = _OZ * M_PI / 180.0f;
        _X = stepDist * std::cos(rad);
        _Y = stepDist * std::sin(rad);
        _Z = 0;
        obj->ModPos_m(_X, _Y, _Z);
        oss << "Obiekt " << _ObjectName << " przesunięty na pozycję: " << obj->GetPos_m() << " krok " << (i + 1) << "/" << steps;
        }
        // Wypisanie stani obiektu w terminalu
        Channel.Send(oss.str());

        // Zatrzymanie wątku na czas kroku, aby symulować ruch w czasie
        std::this_thread::sleep_for(std::chrono::milliseconds(stepTime_ms));
    }

    return true;
}