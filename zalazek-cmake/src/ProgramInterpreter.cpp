#include "../inc/ProgramInterpreter.h"

#include <iostream>
#include <fstream>
#include <memory>
#include <string>

using namespace xercesc;
using namespace std;
// Ładowanie wtyczek przez kostruktor klasy ProgramInterpreter,
ProgramInterpreter::ProgramInterpreter() = default;

bool ProgramInterpreter::Init(const Configuration& rConfig)
{
    std::cout << "=== INICJALIZACJA PROGRAMU ===" << std::endl;

    for (const std::string& libName : rConfig.GetLibNames()) {

        std::cout << "Odczytana biblioteka: "
                  << libName << std::endl;

        if (libName == "libInterp4Move.so") {

            std::cout << "Rejestracja polecenia Move"
                      << std::endl;

            if (!_LibManager.AddPlugin("Move", libName)) {
                std::cerr << "Blad ladowania Move" << std::endl;
                return false;
            }
        }
        else if (libName == "libInterp4Set.so") {

            if (!_LibManager.AddPlugin("Set", libName)) {
                std::cerr << "Blad ladowania Set" << std::endl;
                return false;
            }
        }
        else if (libName == "libInterp4Rotate.so") {

            if (!_LibManager.AddPlugin("Rotate", libName)) {
                std::cerr << "Blad ladowania Rotate" << std::endl;
                return false;
            }
        }
        else if (libName == "libInterp4Pause.so") {

            if (!_LibManager.AddPlugin("Pause", libName)) {
                std::cerr << "Blad ladowania Pause" << std::endl;
                return false;
            }
        }
        else {
            std::cerr << "Nieznana biblioteka: "
                      << libName << std::endl;
            return false;
        }
    }

    _LibManager.PrintCommands();

    return true;
}

// Główna funkcja wykonująca program
bool ProgramInterpreter::ExecProgram(const std::string& FileName_Prog) {
    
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
bool ProgramInterpreter::ReadXMLfile(const std::string& FileName, Configuration &rConfig) {
    try {
        XMLPlatformUtils::Initialize();
    }
    catch (const XMLException& toCatch) {
        char* message = XMLString::transcode(toCatch.getMessage());
        std::cerr << "Error during initialization! :\n";
        std::cerr << "Exception message is: \n"
                  << message << "\n";
        XMLString::release(&message);
        return false;
    }
    SAX2XMLReader* pParser = XMLReaderFactory::createXMLReader();

   pParser->setFeature(XMLUni::fgSAX2CoreNameSpaces, true);
   pParser->setFeature(XMLUni::fgSAX2CoreValidation, true);
   pParser->setFeature(XMLUni::fgXercesDynamic, false);
   pParser->setFeature(XMLUni::fgXercesSchema, true);
   pParser->setFeature(XMLUni::fgXercesSchemaFullChecking, true);

   pParser->setFeature(XMLUni::fgXercesValidationErrorAsFatal, true);

   DefaultHandler* pHandler = new XMLInterp4Config(rConfig);
   pParser->setContentHandler(pHandler);
   pParser->setErrorHandler(pHandler);
   try {
     
     if (!pParser->loadGrammar("config/config.xsd",
                              xercesc::Grammar::SchemaGrammarType,true)) {
       cerr << "!!! Plik grammar/actions.xsd, '" << endl
            << "!!! ktory zawiera opis gramatyki, nie moze zostac wczytany."
            << endl;
       return false;
     }
     pParser->setFeature(XMLUni::fgXercesUseCachedGrammarInParse,true);
     pParser->parse(FileName.c_str());
   }
   catch (const XMLException& Exception) {
            char* sMessage = XMLString::transcode(Exception.getMessage());
            cerr << "Informacja o wyjatku: \n"
                 << "   " << sMessage << "\n";
            XMLString::release(&sMessage);
            return false;
   }
   catch (const SAXParseException& Exception) {
            char* sMessage = XMLString::transcode(Exception.getMessage());
            char* sSystemId = xercesc::XMLString::transcode(Exception.getSystemId());

            cerr << "Blad! " << endl
                 << "    Plik:  " << sSystemId << endl
                 << "   Linia: " << Exception.getLineNumber() << endl
                 << " Kolumna: " << Exception.getColumnNumber() << endl
                 << " Informacja: " << sMessage 
                 << endl;

            XMLString::release(&sMessage);
            XMLString::release(&sSystemId);
            return false;
   }
   catch (...) {
            cout << "Zgloszony zostal nieoczekiwany wyjatek!\n" ;
            return false;
   }

   delete pParser;
   delete pHandler;
   return true;
}