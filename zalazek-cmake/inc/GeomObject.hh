#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH

#include <string>
#include <mutex>
#include "g3dVector.hh" 

typedef g3d::Vector Vector3D;

class GeomObject {
private:
    Vector3D _Pos_m;
    Vector3D _Orient_m;
    std::string _Name;
    std::mutex _Guard;
public:
    GeomObject() = default;
    ~GeomObject() = default;
    std::mutex& GetGuard() { return _Guard; }
    
    const std::string& GetName() const;
    void SetName(const std::string& Name);
    
    const Vector3D& GetPos_m() const;
    const Vector3D& GetOrient_m() const;
    void SetPos_m(float X, float Y, float Z);
    void SetOrient_m(float OX, float OY, float OZ);
    void ModPos_m(float X, float Y, float Z);



    float Get_OX() const { return _Orient_m[0]; }
    float Get_OY() const { return _Orient_m[1]; }
    float Get_OZ() const { return _Orient_m[2]; }
    void Mod_OX(float OX);
    void Mod_OY(float OY);
    void Mod_OZ(float OZ);
};

#endif