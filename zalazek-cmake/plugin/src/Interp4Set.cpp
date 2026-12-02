#include "../inc/Interp4Set.h"
#include <iostream>
#include <sstream>
#include <mutex>
#include "Scene.hh"
#include "ComChannel.hh"

using std::cout;
using std::endl;

extern "C" {
    AbstractInterp4Command* CreateCmdInterp(void);
}

AbstractInterp4Command* CreateCmdInterp(void) {
    return new Interp4Set();
}

Interp4Set::Interp4Set() {}

void Interp4Set::PrintSyntax() const {
    cout << "   Set  NazwaObiektu  wsp_x  wsp_y  wsp_z  kat_OX  kat_OY  kat_OZ" << endl;
}

bool Interp4Set::ReadParams(std::istream& Strm_CmdsList) {
    Strm_CmdsList >> _ObjectName >> _X >> _Y >> _Z >> _OX >> _OY >> _OZ;
    return !Strm_CmdsList.fail();
}

void Interp4Set::PrintCmd() const {
    cout << "Set -- umieść " << _ObjectName << " na pozycji (" << _X << ", " << _Y << ", " << _Z
         << ") o orientacji (" << _OX << ", " << _OY << ", " << _OZ << ")" << endl;
}

bool Interp4Set::ExecCmd(Scene& Scn, ComChannel& Channel) {
    std::shared_ptr<GeomObject> obj = Scn.FindGeomObj(_ObjectName);
    if (obj == nullptr) {
        Scn.AddGeomObj(_ObjectName);
        obj = Scn.FindGeomObj(_ObjectName);
        obj->SetName(_ObjectName);
    }

    std::ostringstream oss;
    {
        std::lock_guard<std::mutex> objLock(obj->GetGuard());
        obj->SetPos_m(_X, _Y, _Z);
        obj->SetOrient_m(_OX, _OY, _OZ);
        oss << "Set: obiekt " << _ObjectName << " ustawiony na pozycji: " << obj->GetPos_m();
    } // tutaj objLock automatycznie odblokowuje mutex

    Channel.Send(oss.str());
    return true;
}