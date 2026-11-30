#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH

#include <string>
#include "g3dVector.hh" 

typedef g3d::Vector Vector3D;

class GeomObject {
private:
    int _Rotation;
    Vector3D _Pos_m;
    Vector3D _Orient_m;
    std::string _Name;

public:
    GeomObject() = default;
    ~GeomObject() = default;

    const std::string& GetName() const;
    void SetName(const std::string& Name);
    
    const Vector3D& GetPos_m() const;
    const Vector3D& GetOrient_m() const;
    Vector3D& ModPos_m(int X, int Y, int Z);
    Vector3D& ModOrient_m(int OX, int OY, int OZ);

    Vector3D& SetPos_m(int X, int Y, int Z);
<<<<<<< HEAD
    Vector3D& SetOrient_m(int OX, int OY, int OZ);
=======
    const int GetRotation() const;
    int ModRotation(int deg);
>>>>>>> addbf8e452b5cc9717f7c1b913908f0e806375a4
};

#endif