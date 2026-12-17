#ifndef UCS_TABLE_CLASS
#define UCS_TABLE_CLASS
#include "UCS.h"

class UCS_table
{
public:
vector<UCS> UcsS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nUCS\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n";
for(unsigned int i=0;i<UcsS.size();i++)
        {UcsS[i].make_dxf_groups();
         result=result+UcsS[i].dxf_ent;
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

void AddUCS(AnsiString Name,unsigned short Flags,unsigned int &hnd)
{
//VportS.push_back(APPID(Name,Flags,hnd));hnd++;

};

};
#endif

 