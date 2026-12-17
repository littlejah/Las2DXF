#ifndef SECTION_TABLE_CLASS
#define SECTION_TABLE_CLASS
#include "APPID_table.h"
#include "VPORT_table.h"
#include "LTYPE_table.h"
#include "LAYER_table.h"
#include "STYLE_table.h"
#include "VIEW_table.h"
#include "UCS_table.h"
#include "BLOCK_RECORD_table.h"
#include "DIMSTYLE_table.h"


class SECTION_TABLES
{
public:
VPORT_table vport_table;
LTYPE_table ltype_table;
LAYER_table layer_table;
STYLE_table style_table;
APPID_table appid_table;
UCS_table ucs_table;
BLOCK_RECORD_table blockrecord_table;
VIEW_table view_table;
DIMSTYLE_table dimstyle_table;
/*
vector<LTYPE> ltype;
vector<LAYER> layer;
vector<STYLE> style;
*/
AnsiString dxf_ent;

void MakeSection(void)
{
dxf_ent="0\nSECTION\n2\nTABLES\n";
vport_table.make_dxf_groups();
dxf_ent=dxf_ent+vport_table.dxf_ent;
ltype_table.make_dxf_groups();
dxf_ent=dxf_ent+ltype_table.dxf_ent;
layer_table.make_dxf_groups();
dxf_ent=dxf_ent+layer_table.dxf_ent;
style_table.make_dxf_groups();
dxf_ent=dxf_ent+style_table.dxf_ent;
view_table.make_dxf_groups();
dxf_ent=dxf_ent+view_table.dxf_ent;
ucs_table.make_dxf_groups();
dxf_ent=dxf_ent+ucs_table.dxf_ent;
appid_table.make_dxf_groups();
dxf_ent=dxf_ent+appid_table.dxf_ent;
dimstyle_table.make_dxf_groups();
dxf_ent=dxf_ent+dimstyle_table.dxf_ent;
blockrecord_table.make_dxf_groups();
dxf_ent=dxf_ent+blockrecord_table.dxf_ent;
dxf_ent=dxf_ent+"0\nENDSEC\n";
};


};
#endif
