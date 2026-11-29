#include "IniFile.h"
#include <iostream>
#include <fstream>

namespace JL
{

IniFile::~IniFile()
{
    for(size_t i = 0; i < m_vecItem.size(); i++)
    {
        IniItem* pItem = m_vecItem[i];
        if(nullptr == pItem)
        {
            continue;
        }
        for(size_t j = 0; j < pItem->vecSecData.size(); j++)
        {
            IniSection* pSec = pItem->vecSecData[j];
            if(nullptr == pSec)
            {
                continue;
            }
            delete pSec;
            pSec = nullptr;
        }
        delete pItem;
        pItem = nullptr;
    }
}

bool IniFile::Save(const char* pFilePath)
{
    std::ofstream ofs(pFilePath,std::ios::out | std::ios::trunc);

    if(!ofs.is_open())
    {
        return false;
    }

    for(int i = 0; i < m_vecItem.size();i++)
    {
        IniItem* pItem = m_vecItem[i];
        if(nullptr == pItem)
        {
            std::cout << "empty pItem" << std::endl;
            continue;
        }
        ofs << pItem->strSectionName << "\n"; 

        for(int j = 0; j < pItem->vecSecData.size();j++)        
        {
            IniSection* pSec = pItem->vecSecData[j];
            if(nullptr == pSec || pSec->strKey.empty() || pSec->strVal.empty())
            {
                continue;
            }
            ofs << pSec->strKey << " = " << pSec->strVal << "\n";
        }
    }

    ofs.close();
    return true;
}

bool IniFile::Load(const char* pFilePath)
{
    return true;
}

void IniFile::AddSection(const char* pSection)
{
    std::string strSec = std::string("[") + pSection + "]";

    for(size_t i = 0; i < m_vecItem.size(); i++) 
    {
        IniItem* pItem = m_vecItem[i];
        if(nullptr == pItem)
        {
            continue;
        }
        // found section
        pItem->strSectionName = strSec.c_str();
        return;
    }

    IniItem* pNewItem = new IniItem;
    pNewItem->strSectionName = strSec.c_str();
    pNewItem->vecSecData.emplace_back(new IniSection);

    m_vecItem.push_back(pNewItem);
}

void IniFile::SetItemInt(const char* pSec,const char* pKey,const char* pVal)
{
}

bool IniFile::FindSection(const char* pSection,IniSection* pOut)
{
    for(size_t i = 0; i < m_vecItem.size(); i++)
    {
        IniItem* pItem = m_vecItem[i];
        if(nullptr == pItem)
        {
            continue;
        }
    }
    
}

}; //end JL