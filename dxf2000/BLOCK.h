#ifndef BLOCK_CLASS
#define BLOCK_CLASS
#include "ENTITIES.h"
#include "vertex.h"
#include "SEC_TABLES.h"
class BLOCK
{
public:
ENTITIES entities;
AnsiString name;
unsigned int handle;
unsigned int owner_handle;
unsigned int endblk_handle;
AnsiString layer_name;
vertex ins_point;
unsigned short flags;
bool is_default;
AnsiString dxf_ent;

BLOCK(AnsiString Name,AnsiString LayerName,vertex Insertion_Point,unsigned short Flags,bool IS_Default,unsigned int &hnd,unsigned int &ownrhnd)
{
name=Name;layer_name=LayerName;ins_point.x=Insertion_Point.x;ins_point.y=Insertion_Point.y;flags=Flags;is_default=IS_Default;
handle=hnd;hnd++;
endblk_handle=hnd;hnd++;
owner_handle=ownrhnd;
};

void make_dxf_groups(AnsiString &result)
{
result="0\nBLOCK\n5\n"+IntToHex((int)handle,1)+"\n330\n"+IntToHex((int)owner_handle,1)+"\n100\nAcDbEntity\n8\n"+layer_name+"\n100\nAcDbBlockBegin\n2\n"+name+"\n70\n"+IntToStr(flags)+"\n";
if (is_default==false)
     {
      result=result+"10\n"+FloatToStrF(ins_point.x,ffGeneral,5,5)+"\n20\n"+(ins_point.y,ffGeneral,5,5)+"\n30\n0\n";
      entities.make_dxf_groups();
      result=result+entities.dxf_ent;

     }
result=result+"0\nENDBLK\n5\n"+IntToHex((int)endblk_handle,1)+"\n100\nAcDbEntity\n8\n"+layer_name+"\n100\nAcDbBlockEnd\n";
dxf_ent=result;
};



void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};


};



#endif