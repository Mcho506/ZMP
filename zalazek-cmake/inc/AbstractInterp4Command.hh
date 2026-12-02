#ifndef ABSTRACTINTERP4COMMAND_HH
#define ABSTRACTINTERP4COMMAND_HH

#include <iostream>

// UWAGA: Nie includujemy tutaj "Scene.hh"! 
// Wystarczy sama zapowiedź, że taka klasa istnieje.
class Scene; 
class ComChannel;
/*!
 * \brief Definiuje interfejs interpretera polecenia.
 */
class AbstractInterp4Command {


private:
    std::string _ObjectName; // Nazwa obiektu, na którym operuje polecenie
    float _Distance;   // Długość drogi (jeśli dotyczy)
    float _Speed;      // Szybkość ruchu obiektu (jeśli dotyczy)
    std::string _Axis; // Oś obrotu (jeśli dotyczy)
    float _Angle;      // Kąt obrotu (jeśli dotyczy)
    float _RotationSpeed; // Szybkość obrotu (jeśli dotyczy)
    float _X; // Współrzędna X (jeśli dotyczy)
    float _Y; // Współrzędna Y (jeśli dotyczy)
    float _Z; // Współrzędna Z (jeśli dotyczy)
    float _OX; // Współrzędna OX (jeśli dotyczy)
    float _OY; // Współrzędna OY (jeśli dotyczy)
    float _OZ; // Współrzędna OZ (jeśli dotyczy)
    int _PauseDuration; // Czas pauzy (jeśli dotyczy)
    public:
    virtual ~AbstractInterp4Command() {}

    /*!
     * \brief Wyświetla składnię polecenia
     */
    virtual void PrintSyntax() const = 0;

    /*!
     * \brief Wyświetla postać bieżącego polecenia (nazwę oraz parametry)
     */
    virtual void PrintCmd() const = 0;

    /*!
     * \brief Czyta wartości parametrów danego polecenia
     */
    virtual bool ReadParams(std::istream& rStrm_CmdList) = 0;

    /*!
     * \brief Wykonuje polecenie na przekazanej scenie
     */
    virtual bool ExecCmd(Scene& Scn, ComChannel& Channel) = 0;
};

#endif