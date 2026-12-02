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
