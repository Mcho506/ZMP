#include "../inc/ProgramInterpreter.h"

#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include "Scene.hh"

// Ładowanie wtyczek przez kostruktor klasy ProgramInterpreter,
ProgramInterpreter::ProgramInterpreter() {
    if (_LibManager.AddAllPlugins() != 0) {
        std::cerr << "Blad: Nie udalo sie zaladowac wszystkich wtyczek!" << std::endl;
    }
}

// Główna funkcja wykonująca program
bool ProgramInterpreter::ExecProgram(const char* FileName_Prog) {
    
    std::ifstream file(FileName_Prog);
    if (!file.is_open()) {
        _CtrlChannel.LockAccess();
        std::cerr << "Blad: Nie mozna otworzyc pliku z programem: " << FileName_Prog << std::endl;
        _CtrlChannel.UnlockAccess();
        return false;
    }

    std::string CmdName;

    while (file >> CmdName) {
        std::shared_ptr<LibInterface> pPlugin = _LibManager.FindPlugin(CmdName);
        if (!pPlugin) {
            _CtrlChannel.LockAccess();
            std::cerr << "Blad: Nie znaleziono wtyczki dla polecenia '" << CmdName << "'." << std::endl;
            _CtrlChannel.UnlockAccess();
            return false;
        }

        // unique_ptr automatycznie zwolni pamięć przy wyjściu z pętli lub przy return false
        std::unique_ptr<AbstractInterp4Command> pCmd(pPlugin->CreateInterpreter());
        if (!pCmd) {
            _CtrlChannel.LockAccess();
            std::cerr << "Blad: Nie udalo sie utworzyc instancji polecenia '" << CmdName << "'." << std::endl;
            _CtrlChannel.UnlockAccess();
            return false;
        }

        if (!pCmd->ReadParams(file)) {
            _CtrlChannel.LockAccess();
            std::cerr << "Blad: Wczytywanie parametrow dla polecenia '" << CmdName << "' nie powiodlo sie." << std::endl;
            _CtrlChannel.UnlockAccess();
            return false;
        }

        // Synchronizacja wypisywania polecenia, aby wątki nie mieszały tekstu na std::cout
        _CtrlChannel.LockAccess();
        pCmd->PrintCmd();
        _CtrlChannel.UnlockAccess();

        // Wykonanie polecenia (wewnątrz ExecCmd blokujesz obiekt sceny i używasz _CtrlChannel do wypisywania)
        if (!pCmd->ExecCmd(_Scn, _CtrlChannel)) {
            _CtrlChannel.LockAccess();
            std::cerr << "Blad: Wykonanie polecenia '" << CmdName << "' nie powiodlo sie." << std::endl;
            _CtrlChannel.UnlockAccess();
            return false;
        }
    }

    return true;
}