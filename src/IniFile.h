#pragma once
#include <vector>
#include <string>

namespace JL
{

typedef struct tagIniSection
{
    std::string strKey;
    std::string strVal;
} IniSection;

typedef struct tagIniItem
{
    std::string strSectionName;
    std::vector<IniSection*> vecSecData;
}IniItem;

class IniFile
{
public:
    IniFile() = default;
    ~IniFile();

    bool Save(const char* pFilePath);
    bool Load(const char* pFilePath);

    void AddSection(const char* pSection);
    void SetItemInt(const char* pSec,const char* pKey,const char* pVal);
    void SetItemDouble();
    void SetItemFloat();
    void SetItemString();
private:
    bool FindSection(const char* pSection,IniSection* pOut);
private:
    std::vector<IniItem*> m_vecItem;
};

}; //end JL
