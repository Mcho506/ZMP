#include <iostream>
#include "g3dVector.hh"

using namespace std;

int main()
{
  float x, y, z;
  z = 0.13;
  x = 1;
  y = 30;
  g3d::Vector  V1(2, 4.0, 5);   // Inicjalizacja z zestawem parametrów
  g3d::Vector  V2{1, 5.3 ,6.1}; // Inicjalizacja z wykorzystaniem listy
  g3d::Vector  V3{x, y, z};              // Inicjalizacja domyślna (wszystkie współrzędne = 0) 
  g3d::Vector  Sum;

  cout << endl;
  cout << "  V1 = " << V1 << endl;
  cout << "  V2 = " << V2 << endl;
  Sum = V1 + V2;
  cout << " Sum = " << Sum << endl;
  cout << endl; 
  cout << "  V3 = " << V3 << endl;
  cout << " V3.X() = " << V3[0] << endl;
  cout << " V3.Y() = " << V3[1] << endl;
  cout << " V3.Z() = " << V3[2] << endl;
}
