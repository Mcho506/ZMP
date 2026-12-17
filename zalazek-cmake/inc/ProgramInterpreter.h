#ifndef PROGRAM_INTERPRETER_H
#define PROGRAM_INTERPRETER_H

#include <stdio.h>
#include "Set4LibInterface.h"
#include "Scene.hh"
#include "Configuration.hh"
#include "ComChannel.hh"
#include <xercesc/sax2/SAX2XMLReader.hpp>
#include <xercesc/sax2/XMLReaderFactory.hpp>
#include <xercesc/sax2/DefaultHandler.hpp>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>
#include "xmlinterp.hh"


class ProgramInterpreter
{
private:
    Set4LibInterface _LibManager;
    Scene _Scn;
    ComChannel _CtrlChannel;

public:
    ProgramInterpreter();
    ~ProgramInterpreter() = default;
    bool Init(const Configuration &rConfig);
    bool ExecProgram(const std::string& FileName);
    bool ReadXMLfile(const std::string& FileName, Configuration &rConfig);

};

#endif // PROGRAM_INTERPRETER_H