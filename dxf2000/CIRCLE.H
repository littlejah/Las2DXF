#ifndef CIRCLE_CLASS
#define CIRCLE_CLASS
#include "vertex.h"
#include <dstring.h>
#include <vector>


class CIRCLE
{
public:
ent_params params;
vertex center;
double radius;
AnsiString dxf_ent;
unsigned int handle;
CIRCLE()
{
center.x=0;
center.y=0;
radius=0;
handle=0;
};


CIRCLE(double CenterX,double CenterY,double Radius)
{
center.x=CenterX;
center.y=CenterY;
radius=Radius;
handle=0;
};
void Set(double CenterX,double CenterY,double Radius)
{
center.x=CenterX;
center.y=CenterY;
radius=Radius;
}
void make_dxf_groups(AnsiString &result)
{

result="0\nCIRCLE\n5\n"+IntToHex((int)handle,1)+"\n";
params.make_dxf_groups();
result=result+params.dxf_ent;
result=result+"100\nAcDbCircle\n10\n"+FloatToStrF(center.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(center.y,ffGeneral,5,10)+"\n30\n0.0\n";
result=result+"40\n"+FloatToStrF(radius,ffGeneral,5,10)+"\n210\n0\n220\n0\n230\n1\n" ;
dxf_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};


};



#endif

 