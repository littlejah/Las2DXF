#ifndef TYPE_VERTEXH
#define TYPE_VERTEXH
class vertex
{
public:
double x;
double y;
AnsiString dxf_ent;
vertex(double x1,double y1)
{
x=x1;y=y1;
};

vertex(void)
{ };
void make_dxf_groups()
{
dxf_ent="10\n"+FloatToStrF(x,ffGeneral,5,5)+"\n20\n"+FloatToStrF(y,ffGeneral,5,5)+"\n30\n0\n";

};

};

class pl_vertex
{
public:
double x;  //10
double y;  //20
double start_width; //40
double end_width;  //41
double bulge;      //42
AnsiString dxf_ent;
pl_vertex(double x1,double y1,double Start_Width,double End_Width,double Bulge)
{
x=x1;y=y1;start_width=Start_Width;end_width=End_Width;bulge=Bulge;
};

pl_vertex(void)
{ };

void make_dxf_groups(void)
{
dxf_ent="10\n"+FloatToStrF(x,ffGeneral,5,5)+"\n20\n"+FloatToStrF(y,ffGeneral,5,5)+"\n40\n"+FloatToStrF(start_width,ffGeneral,5,5)+"\n41\n"+FloatToStrF(end_width,ffGeneral,5,5)+"\n42\n"+FloatToStrF(bulge,ffGeneral,5,5)+"\n";
};

};

class ent_params
{
public:
AnsiString layer_name;  //8
AnsiString line_type;  //6
unsigned short color;  //62
short line_weight;//370
float line_type_scale;//48
AnsiString dxf_ent;

ent_params(AnsiString Layer_Name,AnsiString Line_Type,unsigned short Color, short Line_Weight,float Line_Type_Scale)
{
layer_name=Layer_Name;line_type=Line_Type;color=Color;line_weight=Line_Weight;line_type_scale=Line_Type_Scale;

};
ent_params()
{
layer_name="0";line_type="ByLayer";color=0;line_weight=-3;line_type_scale=1;

};
void make_dxf_groups()
{
dxf_ent="100\nAcDbEntity\n8\n"+layer_name+"\n6\n"+line_type+"\n62\n"+IntToStr((int)color)+"\n370\n"+IntToStr((int)line_weight)+"\n48\n"+FloatToStrF(line_type_scale,ffGeneral,5,5)+"\n";
};


void set(ent_params &params)
{
color=params.color;
line_type=params.line_type;
line_type_scale=params.line_type_scale;
line_weight=params.line_weight;
layer_name=params.layer_name;

}

};


#endif 