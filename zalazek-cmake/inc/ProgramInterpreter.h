#ifndef PROGRAM_INTERPRETER_H
#define PROGRAM_INTERPRETER_H

#include <stdio.h>
#include "Set4LibInterface.h"
#include "Scene.hh"
#include "ComChannel.hh"

class ProgramInterpreter
{
private:
    Set4LibInterface _LibManager;
    Scene _Scn;
    ComChannel _CtrlChannel;

public:
    ProgramInterpreter();
    ~ProgramInterpreter() = default;

    bool ExecProgram(const char* FileName);
};

#endif // PROGRAM_INTERPRETER_H