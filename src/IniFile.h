#pragma once
#include <vector>
#include <string>

namespace JL
{

typedef struct tagIniKv
{
    std::string strKey;
    std::string strVal;
} IniKv;

typedef struct tagIniSection
{
    std::string strSectionName;
    std::vector<IniKv*> vecSecData;
}IniSection;

class IniFile
{
public:
    IniFile();
    ~IniFile();

    bool Save(const char* pFilePath);
    bool Load(const char* pFilePath);

    std::vector<IniSection*> GetAllSection() const {return m_vecSection;}

    IniSection* AddSection(const char* pSection);
    bool SetItemInt(const char* pSec,const char* pKey,int nVal);
    bool SetItemDouble(const char* pSec,const char* pKey,double dVal);
    bool SetItemFloat(const char* pSec,const char* pKey,float fVal);
    bool SetItemBool(const char* pSec,const char* pKey,bool bVal);
    bool SetItemString(const char* pSec,const char* pKey,const std::string& strVal);
    bool SetItemString(const char* pSec,const char* pKey,const char* pVal);

    bool GetItemInt(const char* pSec,const char* pKey,int& nVal);
    bool GetItemFloat(const char* pSec,const char* pKey,float& fVal);
    bool GetItemDouble(const char* pSec,const char* pKey,double& dVal);
    bool GetItemBool(const char* pSec,const char* pKey,bool& bVal);
    bool GetItemString(const char* pSec,const char* pKey,std::string& strVal);
private:
    bool FindSection(const char* pSection,IniSection*& pOut);
    bool FindKv(IniSection* pSection,const char* pKey,IniKv*& pKv);
private:
    std::vector<IniSection*> m_vecSection;
};

}; //end JL
