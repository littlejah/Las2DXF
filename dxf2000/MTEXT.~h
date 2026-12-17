#ifndef TEXT_CLASS
#define TEXT_CLASS
#include <vector>
#include "vertex.h"
//#include "LWPOLYLINE.h"
#define GA_LEFT 0
#define GA_CENTER 1
#define GA_RIGHT 2
#define GA_ALIGNED 3
#define GA_MIDDLE 4
#define GA_FIT 5

#define VA_BASELINE 0
#define VA_BOTTOM 1
#define VA_MIDDLE 2
#define VA_TOP 3

#define TG_MIRRORX 2
#define TG_MIRRORY 4



class STEXT
{
public:
unsigned int handle;
ent_params params;
vertex insert_point;
AnsiString text;
short galign;
short valign;
short tg_flags;
double heigth;
double rotation_angle;
double obligue_angle;
AnsiString style;

AnsiString dxf_ent;

STEXT(vertex in_p,AnsiString txt,AnsiString stl,short galgn,short valgn,double rot_angle,double obl_angle,double h,AnsiString l_name,short color)
{
//layer_name=l_name;color_idx=color;
insert_point.x=in_p.x;insert_point.y=in_p.y;
galign=galgn;valign=valgn;
heigth=h;
style=stl;
text=txt;
rotation_angle=rot_angle;
obligue_angle=obl_angle;
tg_flags=0;
};

void STEXT_set(vertex in_p,AnsiString txt,short galgn,short valgn,int h)
{
insert_point.x=in_p.x;insert_point.y=in_p.y;
galign=galgn;valign=valgn;
heigth=h;
style="STANDART";
text=txt;
};

void Set(double x,double y,AnsiString Text)
{
insert_point.x=x;
insert_point.y=y;
text=Text;
}

void make_dxf_groups(AnsiString &result)
{
result="0\nTEXT\n5\n"+IntToHex((int)handle,1)+"\n";
params.make_dxf_groups();
result=result+params.dxf_ent;
result=result+"100\nAcDbText\n"+"10\n"+FloatToStrF(insert_point.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(insert_point.y,ffGeneral,5,10)+"\n30\n0.0\n";
result=result+"40\n"+FloatToStrF(heigth,ffGeneral,5,10)+"\n1\n"+text+"\n50\n"+FloatToStrF(rotation_angle,ffGeneral,5,10)+"\n51\n"+FloatToStrF(obligue_angle,ffGeneral,5,10)+"\n";
result=result+"7\n"+style+"\n71\n"+IntToStr(tg_flags)+"\n72\n"+AnsiString(galign)+"\n11\n"+FloatToStrF(insert_point.x,ffGeneral,5,10)+"\n21\n"+FloatToStrF(insert_point.y,ffGeneral,5,10)+"\n31\n0.0\n100\nAcDbText\n73\n"+AnsiString(valign)+"\n";
dxf_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};

};














#endif