#ifndef LTYPE_TABLE_CLASS
#define LTYPE_TEBLE_CLASS
#include "LTYPE.h"

class LTYPE_table
{
public:
vector<LTYPE> LtypeS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nLTYPE\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n70\n"+IntToStr(LtypeS.size())+"\n";
for(unsigned int i=0;i<LtypeS.size();i++)
        {LtypeS[i].make_dxf_groups();
         result=result+LtypeS[i].dxf_ent;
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
vector<float> pt;pt.push_back(0);
handle=hnd; hnd++;
LtypeS.push_back(LTYPE("ByLayer","",64,pt,hnd));hnd++;
LtypeS.push_back(LTYPE("ByBlock","",64,pt,hnd));hnd++;
};


void AddLTYPE(LTYPE &ltype,unsigned int &hnd)
{
//AnsiString nm,AnsiString d_text,unsigned short fl,vector<float>pat
LtypeS.push_back(ltype);hnd++;

};



};
#endif

