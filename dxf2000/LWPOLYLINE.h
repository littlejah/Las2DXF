#ifndef LWPOLYLINE_CLASS
#define LWPOLYLINE_CLASS
#include "vertex.h"
#include <dstring.h>
#include <vector>
class LWPOLYLINE
{
public:
vector<pl_vertex> data;
//100 AcDbEntity
ent_params params;
// 100 AcDbPolyline
unsigned int handle; //5
//90 vertex num
unsigned short flags;  //70
float constant_width; //43
AnsiString dxf_ent;
LWPOLYLINE(void)
{
data.clear();
};
LWPOLYLINE(vector<pl_vertex> &vertex_vector,ent_params &Params,unsigned short Flags,float Constant_Width,unsigned int hnd)
{
for(unsigned int i=0;i<vertex_vector.size();i++)data.push_back(vertex_vector[i]);
params.layer_name=Params.layer_name;
params.line_type=Params.line_type;
params.color=Params.color;
params.line_weight=Params.line_weight;
params.line_type_scale=Params.line_type_scale;
flags=Flags;
constant_width=Constant_Width;
handle=hnd;
};

void make_dxf_groups()
{
dxf_ent="0\nLWPOLYLINE\n5\n"+IntToHex((int)handle,1)+"\n";
params.make_dxf_groups();
dxf_ent=dxf_ent+params.dxf_ent;
dxf_ent=dxf_ent+"100\nAcDbPolyline\n90\n"+IntToStr(data.size())+"\n70\n"+IntToStr(flags)+"\n43\n"+FloatToStrF(constant_width,ffGeneral,5,5)+"\n";
for(unsigned int i=0;i<data.size();i++)
        {data[i].make_dxf_groups();dxf_ent=dxf_ent+data[i].dxf_ent;
        }
};

void Clear()
{
data.clear();
};
void AddVertex(pl_vertex &vx)
{
data.push_back(vx);
}
void AddVertex(double x1,double y1,double Start_Width,double End_Width,double Bulge)
{
data.push_back(pl_vertex(x1,y1,Start_Width,End_Width,Bulge));
};

} ;




#endif
