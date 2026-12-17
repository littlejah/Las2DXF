#ifndef STYLE_CLASS
#define STYPE_CLASS

class STYLE
{
public:
AnsiString name;  //2
unsigned short flags; //70
float fixed_h;//40
float width_factor;//41
float oangle;//50
unsigned int handle;
unsigned short tgflags;//71
float lh_used;//42
AnsiString font; //3
AnsiString bigfont;//4
AnsiString dxf_ent;


STYLE(AnsiString nm,unsigned short fl,float f_h,float w_f,float oa,unsigned short tgflgs,float lh_u,AnsiString fnt,AnsiString bigfnt,unsigned int hnd)
{
name=nm;flags=fl;fixed_h=f_h;width_factor=w_f;oangle=oa;tgflags=tgflgs;lh_used=lh_u;font=fnt;bigfont=bigfnt;handle=hnd;
};

void STYLE_set(AnsiString nm,unsigned short fl,float f_h,float w_f,float oa,unsigned short tgflgs,float lh_u,AnsiString fnt,AnsiString bigfnt)
{
name=nm;flags=fl;fixed_h=f_h;width_factor=w_f;oangle=oa;tgflags=tgflgs;lh_used=lh_u;font=fnt;bigfont=bigfnt;
};


void make_dxf_groups(AnsiString &result)
{
result="0\nSTYLE\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTableRecord\n100\nAcDbTextStyleTableRecord\n2\n"+name+"\n70\n"+AnsiString(flags)+"\n40\n"+AnsiString(fixed_h)+"\n41\n"+AnsiString(width_factor);
result=result+"\n50\n"+AnsiString(oangle)+"\n71\n"+AnsiString(tgflags)+"\n42\n"+AnsiString(lh_used)+"\n3\n"+font+"\n4\n"+bigfont+"\n";
dxf_ent=result;
}  ;
void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
} ;

};
#endif