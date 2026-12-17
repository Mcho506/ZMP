#ifndef CONFIGURATION_HH
#define CONFIGURATION_HH

#include "GeomObject.hh"

#include <memory>
#include <iostream>
#include <string>
#include <list>
#include <array>

class Configuration {

  private:
    std::list<std::string> _LibNames;
    std::list<std::shared_ptr<GeomObject>> _Objects;

  public:
    void AddLibName(const std::string &rLibName) {
        _LibNames.push_back(rLibName);
    }
    void AddGeomObject(const std::shared_ptr<GeomObject>& rObj) {
        _Objects.push_back(rObj);
    }
    
    const std::list<std::string>& GetLibNames() const {
        return _LibNames;
    }
    const std::list<std::shared_ptr<GeomObject>>& GetGeomObjects() const {
        return _Objects;
    }
  
};


#endif