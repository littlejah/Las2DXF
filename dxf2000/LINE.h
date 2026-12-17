#ifndef LINE_CLASS
#define LINE_CLASS
#include "vertex.h"
#include <dstring.h>
#include <vector>


class LINE
{
public:
ent_params params;
vertex p1;
vertex p2;
AnsiString dxf_ent;
unsigned int handle;
LINE(vertex t1,vertex t2)
{
p1.x=t1.x;p1.y=t1.y;
p2.x=t2.x;p2.y=t2.y;
handle=0;
};
void Set(double x1,double y1,double x2,double y2)
{
p1.x=x1;
p1.y=y1;
p2.x=x2;
p2.y=y2;
}
void make_dxf_groups(AnsiString &result)
{

result="0\nLINE\n5\n"+IntToHex((int)handle,1)+"\n";
params.make_dxf_groups();
result=result+params.dxf_ent;
result=result+"100\nAcDbLine\n10\n"+FloatToStrF(p1.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(p1.y,ffGeneral,5,10)+"\n30\n0.0\n";
result=result+"11\n"+FloatToStrF(p2.x,ffGeneral,5,10)+"\n21\n"+FloatToStrF(p2.y,ffGeneral,5,10)+"\n31\n0.0\n";
dxf_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};


};



#endif
 