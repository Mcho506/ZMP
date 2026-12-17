#include "../inc/GeomObject.hh"


const std::string& GeomObject::GetName() const {
    return _Name;
}

void GeomObject::SetName(const std::string& Name) {
    _Name = Name;
}

const Vector3D& GeomObject::GetPos_m() const {
    return _Pos_m;
}
void GeomObject::SetType(const std::string& Type) {
    _Type = Type;
}

void GeomObject::SetScale_m(float X, float Y, float Z) {
    _Scale_m = Vector3D(X, Y, Z);
}
void GeomObject::SetShift_m(float X, float Y, float Z) {
    _Shift_m = Vector3D(X, Y, Z);
}
const Vector3D& GeomObject::GetScale_m() {
    return _Scale_m;
}
const Vector3D& GeomObject::GetShift_m() {
    return _Shift_m;
}
const std::array<int, 3>& GeomObject::GetColor() {
    return _Color_m;
}
const std::string& GeomObject::GetType() {
    return _Type;
}
void GeomObject::PrintBasics() const {
    std::cout << "Pozycja: " << _Pos_m << ", Orientacja: " << _Orient_m << ", Skala: " << _Scale_m << ", Przesunięcie: " << _Shift_m << ", Kolor: (" << _Color_m[0] << ", " << _Color_m[1] << ", " << _Color_m[2] << ") " << "Typ: " << _Type << std::endl;
}
void GeomObject::SetColor(int R, int G, int B) {
    _Color_m[0] = R;
    _Color_m[1] = G;
    _Color_m[2] = B;
}


void GeomObject::ModPos_m(float X, float Y, float Z) {
    Vector3D move = Vector3D(X, Y, Z);
    _Pos_m += move;
}
void GeomObject::SetPos_m(float X, float Y, float Z) {
    _Pos_m = Vector3D(X, Y, Z);
}

const Vector3D& GeomObject::GetOrient_m() const {
    return _Orient_m;
}

void GeomObject::Mod_OX(float OX) {
    _Orient_m[0] += OX;
}
void GeomObject::Mod_OY(float OY) {
    _Orient_m[1] += OY;
}
void GeomObject::Mod_OZ(float OZ) {
    _Orient_m[2] += OZ;
}

void GeomObject::SetOrient_m(float OX, float OY, float OZ) {
    _Orient_m = Vector3D(OX, OY, OZ);
}
