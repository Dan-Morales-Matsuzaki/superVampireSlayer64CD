#pragma once
#include <string>
#include "VectorPP.h"



class Action 
{
private:
    std::string m_strName;
    std::string m_strType;
    VectorPP    m_vMousePos = VectorPP(0, 0);

public:
    Action();
    Action(const std::string & a_strName, const std::string & a_strType);
    Action(const std::string& a_strName, const std::string& a_strType, const VectorPP & a_vMousePos);

    const std::string & getName() const;
    const std::string & getType() const;
    const VectorPP& getPos() const;
};
