#ifndef STYLE_TABLE_CLASS
#define STYPE_TABLE_CLASS
#include "STYLE.h"

class STYLE_table
{
public:
vector<STYLE> StyleS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nSTYLE\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n70\n"+IntToStr(StyleS.size())+"\n";
for(unsigned int i=0;i<StyleS.size();i++)
        {StyleS[i].make_dxf_groups();
         result=result+StyleS[i].dxf_ent;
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
StyleS.push_back(STYLE("ByLayer",64,0,1,0,0,2,"TXT","",hnd));hnd++;
};


void AddSTYLE(AnsiString Name,unsigned short Flags,float Fixed_H,float Width_Factor,float Obligue_Angle,unsigned short TextGenFlags,float LastHeigthUsed,AnsiString Font,AnsiString BigFont,unsigned int &hnd)
{
//AnsiString nm,AnsiString d_text,unsigned short fl,vector<float>pat
StyleS.push_back(STYLE(Name,Flags,Fixed_H,Width_Factor,Obligue_Angle,TextGenFlags,LastHeigthUsed,Font,BigFont,hnd));hnd++;

};



};
#endif

 