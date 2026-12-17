#ifndef VIEW_TABLE_CLASS
#define VIEW_TEBLE_CLASS
#include "VIEW.h"

class VIEW_table
{
public:
vector<VIEW> ViewS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nVIEW\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n";
for(unsigned int i=0;i<ViewS.size();i++)
        {ViewS[i].make_dxf_groups();
         result=result+ViewS[i].dxf_ent;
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

void AddVPORT(AnsiString Name,unsigned short Flags,unsigned int &hnd)
{
//VportS.push_back(APPID(Name,Flags,hnd));hnd++;

};

};
#endif

 