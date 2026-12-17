#ifndef SECTION_BLOCKS_CLASS
#define SECTION_BLOCKS_CLASS
#include "BLOCK.h"

class SECTION_BLOCKS
{
public:
vector<BLOCK> blocks;
AnsiString dxf_ent;

void MakeSection(void)
{
dxf_ent="0\nSECTION\n2\nBLOCKS\n";
for(unsigned int i=0;i<blocks.size();i++)
  {blocks[i].make_dxf_groups();
   dxf_ent=dxf_ent+blocks[i].dxf_ent;
  }

dxf_ent=dxf_ent+"0\nENDSEC\n";
};

int GetBlockIdxByName(AnsiString BlockName)
{
for(unsigned int i=0;i<blocks.size();i++)
{
 if (blocks[i].name==BlockName)return i;
}
return -1;
};


};





#endif