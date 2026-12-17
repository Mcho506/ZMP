#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH

#include <string>
#include <mutex>
#include <array>
#include "g3dVector.hh" 

typedef g3d::Vector Vector3D;

class GeomObject {
private:
    Vector3D _Pos_m;
    Vector3D _Orient_m;
    Vector3D _Scale_m;
    Vector3D _Shift_m;
    std::array<int, 3> _Color_m;
    std::string _Name;
    std::string _Type;

    std::mutex _Guard;
public:
    GeomObject() {
        SetShift_m(0.0f, 0.0f, 0.0f);
        SetScale_m(1.0f, 1.0f, 1.0f);
        SetOrient_m(0.0f, 0.0f, 0.0f);
        SetPos_m(0.0f, 0.0f, 0.0f);
        SetColor(128, 128, 128);
    }
    ~GeomObject() = default;
    std::mutex& GetGuard() { return _Guard; }
    
    const std::string& GetName() const;
    void SetName(const std::string& Name);
    
    const Vector3D& GetPos_m() const;


    const Vector3D& GetScale_m();
    const Vector3D& GetShift_m();
    const std::array<int, 3>& GetColor();
    const std::string& GetType();
    void PrintBasics() const;

    const Vector3D& GetOrient_m() const;
    
    void SetPos_m(float X, float Y, float Z);
    
    void SetOrient_m(float OX, float OY, float OZ);
    
    void SetScale_m(float X, float Y, float Z);
    
    void SetShift_m(float X, float Y, float Z);
    
    void ModPos_m(float X, float Y, float Z);

    void SetType(const std::string& Type);

    void SetColor(int R, int G, int B);

    float Get_OX() const { return _Orient_m[0]; }
    float Get_OY() const { return _Orient_m[1]; }
    float Get_OZ() const { return _Orient_m[2]; }
    void Mod_OX(float OX);
    void Mod_OY(float OY);
    void Mod_OZ(float OZ);
};

#endif