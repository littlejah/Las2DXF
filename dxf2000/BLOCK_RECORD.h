#ifndef BLOCKRECORD_CLASS
#define BLOCKRECORD_CLASS
#include <dstring.h>
class BLOCK_RECORD
{
public:
AnsiString name;

unsigned short flags;
unsigned int handle;

AnsiString dxf_ent;
void make_dxf_groups(AnsiString &result)
{
result="0\n\BLOCK_RECORD\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTableRecord\n100\nAcDbBlockTableRecord\n2\n"+name+"\n";
dxf_ent=result;

};
void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};
BLOCK_RECORD(AnsiString Name,unsigned int hnd)
{
name=Name;handle=hnd;
};


};

#endif
 