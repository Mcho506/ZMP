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

    // Czas całkowity ruchu i podział na kroki (np. 10 kroków na sekundę)
    double totalTime_s = _Distance / std::abs(_Speed);
    int steps = std::max(1, static_cast<int>(totalTime_s * 10));
    int stepTime_ms = static_cast<int>((totalTime_s * 1000.0) / steps);

    // Kierunek ruchu: +1 do przodu, -1 do tyłu
    double dir = (_Speed > 0) ? 1.0 : -1.0;
    double stepDist = (_Distance / steps) * dir;

    for (int i = 0; i < steps; ++i) {
        // Jeśli masz mutex w GeomObject, tu wywołaj obj->LockAccess();
        _OZ = obj->Get_OZ();
        double rad = _OZ * M_PI / 180.0;
        _X = stepDist * std::cos(rad);
        _Y = stepDist * std::sin(rad);
        _Z = 0;
        obj->ModPos_m(_X, _Y, _Z);

        std::ostringstream oss;
        oss << "Obiekt " << _ObjectName << " przesunięty na pozycję: " << obj->GetPos_m();
        // Jeśli masz mutex w GeomObject, tu wywołaj obj->UnlockAccess();

        Channel.Send(oss.str());
        std::this_thread::sleep_for(std::chrono::milliseconds(stepTime_ms));
    }

    return true;
}