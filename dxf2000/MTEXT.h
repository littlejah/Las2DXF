#ifndef MTEXT_CLASS
#define MTEXT_CLASS
#include <vector>
#include "vertex.h"
//#include "LWPOLYLINE.h"
#define MT_TOPLEFT 1
#define MT_TOPCENTER 2
#define MT_TOPRIGHT 3
#define MT_MIDDLELEFT 4
#define MT_MIDDLECENTER 5
#define MT_MIDDLERIGHT 6
#define MT_BOTTOMLEFT 7
#define MT_BOTTOMCENTER 8
#define MT_BOTTOMRIGHT 9

#define MT_LEFT2RIGHT 1
#define MT_TOP2BOTTOM 3
#define MT_BYSTYLE 5



class MTEXT
{
public:
unsigned int handle;
ent_params params;
vertex insert_point;
double text_height;//40
double rect_width;//41
short  attachment_point;//71
short  drawing_direction;//72
vector<AnsiString> lines;//3
AnsiString text_style;//7
double rotation_angle;//50
short  line_spasing;//73
double line_spasing_factor;//44

AnsiString dxf_ent;

MTEXT(vertex in_p,double RecWidth,double TextHeigth,short AttachmentPoint,short DrawingDirection)
{
//layer_name=l_name;color_idx=color;
insert_point.x=in_p.x;insert_point.y=in_p.y;
text_height=TextHeigth;//40
rect_width=RecWidth;//41
attachment_point=AttachmentPoint;//71
drawing_direction=DrawingDirection;//72
lines.clear();//3
text_style="STANDART";//7
rotation_angle=0;//50
line_spasing=1;//73
line_spasing_factor=1;//44
};

MTEXT(void)
{
//layer_name=l_name;color_idx=color;
insert_point.x=0;insert_point.y=0;
text_height=1;//40
rect_width=10;//41
attachment_point=MT_TOPLEFT;//71
drawing_direction=MT_BYSTYLE;//72
lines.clear();//3
text_style="STANDART";//7
rotation_angle=0;//50
line_spasing=1;//73
line_spasing_factor=1;//44
};


void Set(double x,double y)
{
insert_point.x=x;
insert_point.y=y;
}
void AddLine(AnsiString &line)
{
AnsiString temp=line+"\\P";
lines.push_back(temp);
}

void ClearLines(void)
{
lines.clear();
}

void make_dxf_groups(AnsiString &result)
{
result="0\nMTEXT\n5\n"+IntToHex((int)handle,1)+"\n";
params.make_dxf_groups();
result=result+params.dxf_ent;
result=result+"100\nAcDbMText\n"+"10\n"+FloatToStrF(insert_point.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(insert_point.y,ffGeneral,5,10)+"\n30\n0.0\n";
result=result+"40\n"+FloatToStrF(text_height,ffGeneral,5,10)+"\n41\n"+FloatToStrF(rect_width,ffGeneral,5,10)+"\n71\n"+IntToStr(attachment_point)+"\n72\n"+IntToStr(drawing_direction)+"\n";
for(unsigned int i=0;i<lines.size();i++)
{
result=result+"3\n"+lines[i]+"\n";
}
result=result+"7\n"+text_style+"\n50\n"+FloatToStrF(rotation_angle,ffGeneral,5,10)+"\n73\n"+IntToStr(line_spasing)+"\n44\n"+FloatToStrF(line_spasing_factor,ffGeneral,5,10)+"\n";

dxf_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};

};














#endif