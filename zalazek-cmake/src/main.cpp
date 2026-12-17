#include <iostream>
#include <thread>
#include "ProgramInterpreter.h"
#include "Configuration.hh"

int main(int argc, char** argv) {

    // sprawdzenie czy podano nazwy plików jako argumenty wywołania programu,
    // jeśli nie, użyj domyślnych nazw plików
    if (argc < 2) {
        std::cerr << "Blad: Nie podano nazwy pliku z konfiguracja XML." << std::endl;
        return 1;
    }
    std::string file1 = "cmd1.txt";
    std::string file2 = "cmd2.txt";
    const std::string configfile = argv[1];
    
    
    const std::string xmlconfig = "config/" + configfile;
    Configuration Config;
    ProgramInterpreter Interpreter;


    if (!Interpreter.ReadXMLfile(xmlconfig, Config)) {
        std::cerr << "Blad: Nie udalo sie wczytac pliku XML z konfiguracja." << std::endl;
        return 1;
    }
    if (!Interpreter.Init(Config)) {
        std::cerr << "Blad: Nie udalo sie zainicjalizowac programu." << std::endl;
        return 1;
    }

    // Uruchomienie dwóch wątków czytających dwa różne pliki równolegle
    std::thread t1(&ProgramInterpreter::ExecProgram, &Interpreter, file1);
    std::thread t2(&ProgramInterpreter::ExecProgram, &Interpreter, file2);

    // Oczekiwanie na zakończenie obu wątków
    t1.join();
    t2.join();

    std::cout << "Koniec programu" << std::endl;
    return 0;
}