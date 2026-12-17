#ifndef BLOCKRECORD_TABLE_CLASS
#define BLOCKRECORD_TABLE_CLASS
#include "BLOCK_RECORD.h"

class BLOCK_RECORD_table
{
public:
vector<BLOCK_RECORD> BlockRecordS;
unsigned int handle;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nTABLE\n2\nBLOCK_RECORD\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTable\n";
for(unsigned int i=0;i<BlockRecordS.size();i++)
        {BlockRecordS[i].make_dxf_groups();
         result=result+BlockRecordS[i].dxf_ent;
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
BlockRecordS.push_back(BLOCK_RECORD("*MODEL_SPACE ",hnd));hnd++;
BlockRecordS.push_back(BLOCK_RECORD("*PAPER_SPACE ",hnd));hnd++;
};

void CreateDefault(unsigned int &hnd)
{
handle=hnd;hnd++;
//BlockRecordS.push_back(BLOCK_RECORD("*MODEL_SPACE ",hnd));hnd++;
//BlockRecordS.push_back(BLOCK_RECORD("*PAPER_SPACE ",hnd));hnd++;

//handle=hnd; hnd++;
//AppIdS.push_back(APPID("ACAD",0,hnd));hnd++;
};

void AddBLOCKRECORD(AnsiString Name,unsigned int &hnd)
{
BlockRecordS.push_back(BLOCK_RECORD(Name,hnd));hnd++;

};

int FindByName(AnsiString Name)
{
for (unsigned int i=0;i<BlockRecordS.size();i++)
{if(Name==BlockRecordS[i].name)return BlockRecordS[i].handle; }

return -1;


}


};
#endif

