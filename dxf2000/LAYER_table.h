#ifndef LAYER_TABLE_CLASS
#define LAYER_TABLE_CLASS
#include "LAYER.h"

class LAYER_table
{
public:
vector<LAYER> LayerS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nLAYER\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n70\n"+IntToStr(LayerS.size())+"\n";
for(unsigned int i=0;i<LayerS.size();i++)
        {LayerS[i].make_dxf_groups();
         result=result+LayerS[i].dxf_ent;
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
LayerS.push_back(LAYER("0","ByLayer",255,0.1,0,hnd,0,handle));hnd++;
};
void AddLAYER(AnsiString Name,AnsiString LineType,int Color,float l_width,unsigned short Flags,unsigned int &hnd)
{
//LayersS.push_back(APPID(Name,Flags,hnd));hnd++;
LayerS.push_back(LAYER(Name,LineType,Color,l_width,Flags,hnd,0,handle));hnd++;
};



};
#endif
 