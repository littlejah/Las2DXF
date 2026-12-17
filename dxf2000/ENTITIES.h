#ifndef ENTITIES_CLASS
#define ENTITIES_CLASS
#include "LWPOLYLINE.h"
#include "HATCH.h"
#include "TEXT.h"
#include "LINE.h"
#include "CIRCLE.h"
#include "MTEXT.h"
class ENTITIES
{
public:
vector<LWPOLYLINE> lwpolylines;
vector<STEXT> stext;
vector<HATCH> hatch;
vector<LINE> lines;
vector<CIRCLE> circles;
vector<MTEXT> mtext;
AnsiString dxf_ent;
void make_dxf_groups(AnsiString &result)
{
for(unsigned i=0;i<lwpolylines.size();i++)
     {lwpolylines[i].make_dxf_groups();result=result+lwpolylines[i].dxf_ent;}
for(unsigned i=0;i<hatch.size();i++)
     {hatch[i].make_dxf_groups();result=result+hatch[i].dxf_ent;}
for(unsigned i=0;i<stext.size();i++)
     {stext[i].make_dxf_groups();result=result+stext[i].dxf_ent;}
for(unsigned i=0;i<lines.size();i++)
     {lines[i].make_dxf_groups();result=result+lines[i].dxf_ent;}
for(unsigned i=0;i<circles.size();i++)
     {circles[i].make_dxf_groups();result=result+circles[i].dxf_ent;}
for(unsigned i=0;i<mtext.size();i++)
     {mtext[i].make_dxf_groups();result=result+mtext[i].dxf_ent;}
dxf_ent=result;
}

void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
}

void Add(LWPOLYLINE &lwpolyline,unsigned int &hnd)
{
lwpolyline.handle=hnd;hnd++;
lwpolylines.push_back(lwpolyline);
};

void Add(HATCH &Hatch,unsigned int &hnd)
{
Hatch.handle=hnd;hnd++;
hatch.push_back(Hatch);
};
void Add(STEXT &Text,unsigned int &hnd)
{
Text.handle=hnd;hnd++;
stext.push_back(Text);
};
void Add(LINE &Line,unsigned int &hnd)
{
Line.handle=hnd;hnd++;
lines.push_back(Line);
};
void Add(CIRCLE &Circle,unsigned int &hnd)
{
Circle.handle=hnd;hnd++;
circles.push_back(Circle);
};

void Add(MTEXT &Mtext,unsigned int &hnd)
{
Mtext.handle=hnd;hnd++;
mtext.push_back(Mtext);
};


};


#endif
