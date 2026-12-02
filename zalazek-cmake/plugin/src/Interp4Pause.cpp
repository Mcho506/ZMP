#include <iostream>
#include <thread>
#include <chrono>
#include "../inc/Interp4Pause.h"
#include "Scene.hh"
#include "ComChannel.hh"

using std::cout;
using std::endl;

extern "C" {
    AbstractInterp4Command* CreateCmdInterp(void);
}

AbstractInterp4Command* CreateCmdInterp(void) {
    return new Interp4Pause();
}

Interp4Pause::Interp4Pause() : _Time_ms(0) {}

void Interp4Pause::PrintSyntax() const {
    cout << "   Pause  CzasPauzy[ms]" << endl;
}

bool Interp4Pause::ReadParams(std::istream& Strm_CmdsList) {
    Strm_CmdsList >> _Time_ms;
    return !Strm_CmdsList.fail() && _Time_ms >= 0;
}

void Interp4Pause::PrintCmd() const {
    cout << "Pause -- zatrzymaj na " << _Time_ms << " ms" << endl;
}

bool Interp4Pause::ExecCmd(Scene& Scn, ComChannel& Channel) {
    (void)Scn; // Scena nie jest tu używana
    Channel.Send("Pause: zatrzymanie wątku na " + std::to_string(_Time_ms) + " ms");
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(_Time_ms)));
    return true;
}