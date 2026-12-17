#ifndef DXFR14
#define DXFR14
#include <vector.h>
#include <math.h>
#include <iostream.h>
#include <fstream>
#include <dstring.h>
#include "vertex.h"
#include "SEC_HEADER.h"
#include "SEC_TABLES.h"
#include "SEC_BLOCKS.h"
#include "SEC_ENTITIES.h"
#include "SECTION_OBJECTS.h"
#include <io.h>
#include <sys\stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys\stat.h>




class R14DXF
{
private:
unsigned int curr_handle;
AnsiString filename;
SECTION_HEADER section_header;
SECTION_TABLES section_tables;
SECTION_BLOCKS section_blocks;
SECTION_ENTITIES section_entities;
SECTION_OBJECTS section_objects;
public:
AnsiString dxf_ent;
R14DXF()
{
curr_handle=1;
};





void CreateDefaultAPPIDTable(void)
{
section_tables.appid_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void CreateDefaultUCSTable(void)
{
section_tables.ucs_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void CreateDefaultDIMSTYLETable(void)
{
section_tables.dimstyle_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void CreateDefaultVPORTTable(void)
{
section_tables.vport_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void CreateDefaultVIEWTable(void)
{
section_tables.view_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void CreateDefaultLAYERTable(void)
{
section_tables.layer_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void CreateDefaultSTYLETable(void)
{
section_tables.style_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void AddSTYLEtableRecord(AnsiString Name,unsigned short Flags,float Fixed_H,float Width_Factor,float Obligue_Angle,unsigned short TextGenFlags,float LastHeigthUsed,AnsiString Font,AnsiString BigFont)
{
section_tables.style_table.AddSTYLE(Name,Flags,Fixed_H,Width_Factor, Obligue_Angle,TextGenFlags,LastHeigthUsed,Font,BigFont,curr_handle);
section_header.UpdateHandleSeed(curr_handle);
}



void AddAPPIDtableRecord(AnsiString name,unsigned short flags)
{
section_tables.appid_table.AddAPPID(name,flags,curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void AddLAYERtableRecord(AnsiString name,AnsiString linestyle,int color,float l_width,unsigned short fl)
{
section_tables.layer_table.AddLAYER(name,linestyle,color,l_width,fl,curr_handle);
section_header.UpdateHandleSeed(curr_handle);
}

void CreateDefaultLTYPETable(void)
{
section_tables.ltype_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
}

void AddLTYPETableRecord(AnsiString Name,AnsiString Descriptive_text,unsigned short Flags,vector<float>pat )
{
section_tables.ltype_table.AddLTYPE(LTYPE(Name,Descriptive_text,Flags,pat,curr_handle),curr_handle);
section_header.UpdateHandleSeed(curr_handle);
}


void CreateDefaultBLOCK_RECORD_Table(void)
{
section_tables.blockrecord_table.CreateDefault(curr_handle);
section_header.UpdateHandleSeed(curr_handle);
};

void AddBLOCK_RECORDTableRecord(AnsiString Name)
{
section_tables.blockrecord_table.AddBLOCKRECORD(Name,curr_handle);
section_header.UpdateHandleSeed(curr_handle);
}


void CreateTableSection(void)
{
section_tables.vport_table.Create(curr_handle);
section_tables.ltype_table.Create(curr_handle);
section_tables.layer_table.Create(curr_handle);
section_tables.style_table.Create(curr_handle);
section_tables.view_table.Create(curr_handle);
section_tables.ucs_table.Create(curr_handle);
section_tables.blockrecord_table.Create(curr_handle);
section_tables.appid_table.Create(curr_handle);

}

void CreateBlocksSection(void)
{
int block_owner_handle;
section_tables.blockrecord_table.AddBLOCKRECORD("*Model_Space",curr_handle);
block_owner_handle=section_tables.blockrecord_table.FindByName("*Model_Space");
section_blocks.blocks.push_back(BLOCK("*Model_Space","0",vertex(0,0),0,true,curr_handle,block_owner_handle));
section_tables.blockrecord_table.AddBLOCKRECORD("*Paper_Space",curr_handle);
block_owner_handle=section_tables.blockrecord_table.FindByName("*Paper_Space");
section_blocks.blocks.push_back(BLOCK("*Paper_Space","0",vertex(0,0),0,true,curr_handle,block_owner_handle));
section_header.UpdateHandleSeed(curr_handle);

}

void AddBlockDefinition(BLOCK &blk)
{
int block_owner_handle;
section_tables.blockrecord_table.AddBLOCKRECORD(blk.name,curr_handle);
block_owner_handle=section_tables.blockrecord_table.FindByName(blk.name);
section_blocks.blocks.push_back(BLOCK(blk.name,blk.layer_name,blk.ins_point,blk.flags,blk.is_default,curr_handle,block_owner_handle));
}

int GetBlockIdxByName(AnsiString Block_name)
{
return section_blocks.GetBlockIdxByName(Block_name);

}
void CreateObjectsSection()
{
section_objects.Create(curr_handle);
section_header.UpdateHandleSeed(curr_handle);

}


void CreateDefault(void)
{
//curr_handle=1;
CreateDefaultVPORTTable();
CreateDefaultLTYPETable();
CreateDefaultLAYERTable();
CreateDefaultSTYLETable();
CreateDefaultAPPIDTable();
CreateDefaultUCSTable();
CreateDefaultVIEWTable();
CreateDefaultDIMSTYLETable();
CreateDefaultBLOCK_RECORD_Table();
CreateBlocksSection();
CreateObjectsSection();


};






void make_dxf_group(void)
{
section_header.MakeSection();
dxf_ent=section_header.dxf_ent;
section_tables.MakeSection();
dxf_ent=dxf_ent+section_tables.dxf_ent;
section_blocks.MakeSection();
dxf_ent=dxf_ent+section_blocks.dxf_ent;
section_entities.MakeSection();
dxf_ent=dxf_ent+section_entities.dxf_ent;
section_objects.MakeSection();
dxf_ent=dxf_ent+section_objects.dxf_ent;
dxf_ent=dxf_ent+"0\nEOF";


}

void Add(LWPOLYLINE &lwpolyline)
{
section_entities.Add(lwpolyline,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(HATCH &hatch)
{
section_entities.Add(hatch,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(STEXT &text)
{
section_entities.Add(text,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(LINE &Line)
{
section_entities.Add(Line,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(CIRCLE &Circle)
{
section_entities.Add(Circle,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(MTEXT &Mtext)
{
section_entities.Add(Mtext,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};


void Add(int BlockIdx,LWPOLYLINE &lwpolyline)
{
section_blocks.blocks[BlockIdx].entities.Add(lwpolyline,curr_handle);
//section_entities.Add(lwpolyline,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(int BlockIdx,HATCH &hatch)
{
section_blocks.blocks[BlockIdx].entities.Add(hatch,curr_handle);
//section_entities.Add(hatch,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(int BlockIdx,STEXT &text)
{
section_blocks.blocks[BlockIdx].entities.Add(text,curr_handle);
//section_entities.Add(text,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};
void Add(int BlockIdx,LINE &Line)
{
section_blocks.blocks[BlockIdx].entities.Add(Line,curr_handle);
//section_entities.Add(Line,curr_handle);
section_header.UpdateHandleSeed(curr_handle);

};

bool Write (AnsiString FileName)
{
make_dxf_group();
/*int ohnd;
if((ohnd=open(FileName.c_str(),O_RDWR|O_TEXT|O_CREAT|S_IREAD|S_IWRITE))==-1)
 {
  return false;
 }
write (ohnd,dxf_ent.c_str(),dxf_ent.Length());
close(ohnd);
return true; */
TStringList *file=new TStringList;
file->Text=dxf_ent;
file->SaveToFile(FileName);
delete file;



};



} ;
#endif
