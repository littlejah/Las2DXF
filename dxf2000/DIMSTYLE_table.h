#ifndef DIMSTYLE_TABLE_CLASS
#define DIMSTYLE_TABLE_CLASS
#include "DIMSTYLE.h"

class DIMSTYLE_table
{
public:
vector<DIMSTYLE> DimStyleS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nDIMSTYLE\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n70\n"+IntToStr(DimStyleS.size())+"\n100\nAcDbDimStyleTable\n";
for(unsigned int i=0;i<DimStyleS.size();i++)
        {DimStyleS[i].make_dxf_groups();
         result=result+DimStyleS[i].dxf_ent;
        };
result=result+"0\nENDTAB\n";
dxf_ent=result;

};
void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};

void Create( unsigned int &hnd)
{
handle=hnd; hnd++;
};

void CreateDefault(unsigned int &hnd)
{
handle=hnd; hnd++;
//handle=hnd; hnd++;
//AppIdS.push_back(APPID("ACAD",0,hnd));hnd++;
};

void AddDIMSTYLE(AnsiString Name,unsigned short Flags,unsigned int &hnd)
{
//VportS.push_back(APPID(Name,Flags,hnd));hnd++;

};

};
#endif

 