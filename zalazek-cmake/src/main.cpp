#include <iostream>
#include <thread>
#include "ProgramInterpreter.h"

int main(int argc, char** argv) {
    // sprawdzenie czy podano nazwy plików jako argumenty wywołania programu,
    // jeśli nie, użyj domyślnych nazw plików
    const char* file1 = (argc > 1) ? argv[1] : "cmd1.txt";
    const char* file2 = (argc > 2) ? argv[2] : "cmd2.txt";

    ProgramInterpreter Interpreter;

    // Uruchomienie dwóch wątków czytających dwa różne pliki równolegle
    std::thread t1(&ProgramInterpreter::ExecProgram, &Interpreter, file1);
    std::thread t2(&ProgramInterpreter::ExecProgram, &Interpreter, file2);

    // Oczekiwanie na zakończenie obu wątków
    t1.join();
    t2.join();

    std::cout << "Koniec programu" << std::endl;
    return 0;
}