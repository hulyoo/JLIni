#include "IniFile.h"
#include <iostream>
#include <cstring>
#include <fstream>

namespace JL
{

IniFile::IniFile()
    :m_vecSection(0)
{

}

IniFile::~IniFile()
{
    for(auto iter = m_vecSection.begin(); iter != m_vecSection.end();)
    {
        if(nullptr == *iter)
        {
            continue;
        }
        for(auto iterInner = (*iter)->vecSecData.begin(); 
            iterInner != (*iter)->vecSecData.end();)
        { 
            if(nullptr == *iterInner)
            {
                continue;
            }
            delete *iterInner;
           iterInner = (*iter)->vecSecData.erase(iterInner); 
        }

        delete *iter;
        iter = m_vecSection.erase(iter);
    }
}

bool IniFile::Save(const char* pFilePath)
{
    std::ofstream ofs(pFilePath,std::ios::out | std::ios::trunc);

    if(!ofs.is_open())
    {
        return false;
    }

    for(int i = 0; i < m_vecSection.size();i++)
    {
        IniSection* pSection = m_vecSection[i];
        if(nullptr == pSection)
        {
            continue;
        }

        std::string strSec = "[" + pSection->strSectionName + "]";
        ofs << strSec << "\n"; 

        for(int j = 0; j < pSection->vecSecData.size();j++)        
        {
            IniKv* pKv = pSection->vecSecData[j];
            if(nullptr == pKv || pKv->strKey.empty() || pKv->strVal.empty())
            {
                continue;
            }
            ofs << pKv->strKey << " = " << pKv->strVal << "\n";
        }
    }

    ofs.close();
    return true;
}

bool IniFile::Load(const char* pFilePath)
{
    std::ifstream ifs(pFilePath,std::ios::in);

    if(!ifs.is_open())
    {
        return false;
    }

    std::string str;

    while(getline(ifs,str))
    {
        // if(str.front() = "[" && str.back() == "]")
        {

        }
    }

    return true;
}

IniSection* IniFile::AddSection(const char* pSection)
{

    IniSection* pOut;
    if(FindSection(pSection,pOut))
    {
        pOut->strSectionName = pSection;
        return pOut;  
    }

    IniSection* pNewSection = new IniSection;
    pNewSection->strSectionName = pSection;
    pNewSection->vecSecData = {};

    m_vecSection.push_back(pNewSection);

    return pNewSection;
}



bool IniFile::SetItemInt(const char* pSec,const char* pKey,int nVal)
{
    return SetItemString(pSec,pKey,std::to_string(nVal));
}

bool IniFile::SetItemFloat(const char* pSec,const char* pKey,float fVal)
{
    return SetItemString(pSec,pKey,std::to_string(fVal));
}

bool IniFile::SetItemDouble(const char* pSec,const char* pKey,double dVal)
{
    return SetItemString(pSec,pKey,std::to_string(dVal));
}

bool IniFile::SetItemString(const char* pSec,const char* pKey,const std::string& strVal)
{
    return SetItemString(pSec,pKey,strVal.c_str());
}

bool IniFile::SetItemString(const char* pSec,const char* pKey,const char* pVal)
{
    IniSection* pOut = nullptr;
    if(!FindSection(pSec,pOut))
    {
        pOut = AddSection(pSec);
    }

    IniKv* pKv = nullptr;
    if(!FindKv(pOut,pKey,pKv))
    {
        std::cout << "not found kv" << std::endl;
        pKv = new IniKv;
        pOut->vecSecData.push_back(pKv);
    }

    pKv->strKey = pKey;
    pKv->strVal = pVal;

    return true;
}

bool IniFile::FindSection(const char* pSection,IniSection*& pOut)
{
    for(size_t i = 0; i < m_vecSection.size(); i++)
    {
        IniSection* pSec = m_vecSection[i];
        if(nullptr == pSec || 0 != strcmp(pSec->strSectionName.c_str(),pSection))
        {
            continue;
        }
        pOut = pSec;
        return true;
    }
    return false; 
}

bool IniFile::FindKv(IniSection* pSection,const char* pKey,IniKv*& pKv)
{
   if(nullptr == pSection) 
   {
        pKv = nullptr;
        return false;
   }
   std::cout << pSection->vecSecData.size() << std::endl;
   for(size_t i = 0; i < pSection->vecSecData.size();i++)
   {
        IniKv* pTmp = pSection->vecSecData[i];
        if(nullptr == pTmp || 0 != strcmp(pTmp->strKey.c_str(),pKey))
        {
            continue;
        }
        pKv = pTmp;
        return true;
   }
   return false;
}

}; //end JL