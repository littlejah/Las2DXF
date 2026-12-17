#ifndef APPID_TABLE_CLASS
#define APPID_TABLE_CLASS
#include "APPID.h"

class APPID_table
{
public:
vector<APPID> AppIdS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nAPPID\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n70\n"+IntToStr(AppIdS.size())+"\n";
for(unsigned int i=0;i<AppIdS.size();i++)
        {AppIdS[i].make_dxf_groups();
         result=result+AppIdS[i].dxf_ent;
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
AppIdS.push_back(APPID("ACAD",0,hnd));hnd++;
};
void AddAPPID(AnsiString Name,unsigned short Flags,unsigned int &hnd)
{
AppIdS.push_back(APPID(Name,Flags,hnd));hnd++;

};



};
#endif