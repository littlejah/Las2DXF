#ifndef LAYER_CLASS
#define LAYER_CLASS
#include <dstring.h>
class LAYER
{
public:
AnsiString l_name;
AnsiString lstyle;
unsigned int handle;
unsigned int plot_style_handle;
unsigned int owner_handle;
int color_num;
unsigned short flags;
float line_width;
AnsiString dxf_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nLAYER\n5\n"+IntToHex((int)handle,1)+"\n330\n"+IntToHex((int)owner_handle,1)+"\n100\nAcDbSymbolTableRecord\n100\nAcDbLayerTableRecord\n2\n"+l_name+"\n70\n"+AnsiString(flags)+"\n62\n "+AnsiString(color_num)+"\n6\n"+lstyle+"\n370\n"+FloatToStr(line_width)+"\n390\n"+IntToHex((int)plot_style_handle,1)+"\n";
dxf_ent=result;
};

void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};



LAYER(AnsiString name,AnsiString linestyle,int color,float l_width,unsigned short fl,unsigned int hnd,unsigned int ps_handle,unsigned int ownr_hnd)
{
l_name=name;lstyle=linestyle;color_num=color;flags=fl;handle=hnd;plot_style_handle=ps_handle;owner_handle=ownr_hnd;line_width=l_width;
};

void LAYER_set(AnsiString name,AnsiString linestyle,int color,unsigned short fl)
{
l_name=name;lstyle=linestyle;color_num=color;flags=fl;
};

};

#endif






