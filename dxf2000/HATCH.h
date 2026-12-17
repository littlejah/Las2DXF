#ifndef HATCH_CLASS
#define HATCH_CLASS
#include <vector>
#include "vertex.h"
#include "LWPOLYLINE.h"
#define BP_DEFAULT 0
#define BP_EXTERNAL 1
#define BP_POLYLINE 2
#define BP_DERIVED 4
#define BP_TEXTBOX 8
#define BP_OUTERMOST 16
#define ET_LINE 1
#define ET_C_ARC 2
#define ET_E_ARC 4
#define ET_SPLINE 4


class pattern_line
{
public:
vector<float> dash;
float angle; //53
vertex basepoint;//43 44
vertex offset;//45 46
//dash num 79 , 49 dash
AnsiString dxf_ent;
pattern_line (float Angle,vertex BasePoint,vertex Offset,vector<float> Dash_pat)
{
dash.clear();
for (unsigned int i=0;i<Dash_pat.size();i++)dash.push_back(Dash_pat[i]);
angle=Angle;
basepoint.x=BasePoint.x;basepoint.y=BasePoint.y;
offset.x=Offset.x;offset.y=Offset.y;
};
void make_dxf_groups()
{
dxf_ent="53\n"+FloatToStrF(angle,ffGeneral,5,5)+"\n43\n"+FloatToStrF(basepoint.x,ffGeneral,5,5)+"\n44\n"+FloatToStrF(basepoint.y,ffGeneral,5,5)+"\n45\n"+FloatToStrF(offset.x,ffGeneral,5,5)+"\n46\n"+FloatToStrF(offset.y,ffGeneral,5,5);
dxf_ent=dxf_ent+"\n79\n"+IntToStr(dash.size())+"\n";
for(unsigned int i=0;i<dash.size();i++)dxf_ent=dxf_ent+"49\n"+FloatToStrF(dash[i],ffGeneral,5,5)+"\n";
};

void SetAngleAndScale(float Angle,float Scale)
{
angle=angle+Angle;
if(angle>360)angle=angle-360;
basepoint.x=basepoint.x*Scale;
basepoint.y=basepoint.y*Scale;
offset.x=offset.x*Scale;
offset.y=offset.y*Scale;
for(unsigned int i=0;i<dash.size();i++)dash[i]=dash[i]*Scale;
};

};



class pattern_data
{
public:
AnsiString name;
vector<pattern_line> pat_lines;
AnsiString dxf_ent;
pattern_data()
{pat_lines.clear();};
void make_dxf_groups(void)
{
dxf_ent="";
for(unsigned int i=0;i<pat_lines.size();i++)
   {pat_lines[i].make_dxf_groups();
    dxf_ent=dxf_ent+pat_lines[i].dxf_ent;

   }

}
int GetNumLines(void)
{
return pat_lines.size();
};
void SetAngleAndScale(float Angle,float Scale)
{
for(unsigned int i=0;i<pat_lines.size();i++)pat_lines[i].SetAngleAndScale(Angle,Scale);

};


};


class BP_polyline
{
public:
vector<pl_vertex> data;
bool is_bulge;//72
bool is_closed;//73
unsigned int pt_hnd;
//93 polyline num vertices
AnsiString dxf_ent;
unsigned short flags;//92
BP_polyline()
{
flags=flags;is_bulge=false;is_closed=true;data.clear();pt_hnd=0;
};
void Create(LWPOLYLINE &polyline,unsigned short Flags)
{
//перепих значений вершин
for(unsigned int i=0;i<polyline.data.size();i++)
  {data.push_back(polyline.data[i]);
   if(polyline.data[i].bulge!=0)is_bulge=true;
  };
is_closed=polyline.flags;
flags=Flags|BP_POLYLINE;
pt_hnd=polyline.handle;
};
void make_dxf_groups(void)
{
dxf_ent="92\n"+IntToStr(flags)+"\n72\n"+ IntToStr(is_bulge)+"\n73\n"+IntToStr(is_closed)+"\n93\n"+IntToStr(data.size())+"\n";
for (unsigned int i=0;i<data.size();i++)
       {dxf_ent=dxf_ent+"10\n"+FloatToStrF(data[i].x,ffGeneral,5,5)+"\n20\n"+FloatToStrF(data[i].y,ffGeneral,5,5)+"\n";
        if(data[i].bulge!=0){dxf_ent=dxf_ent+"42\n"+FloatToStrF(data[i].bulge,ffGeneral,5,5)+"\n";is_bulge=true;}
       }
if (pt_hnd==0)
   {dxf_ent=dxf_ent+"97\n0\n";}
else
   {dxf_ent=dxf_ent+"97\n1\n330\n"+IntToHex((int)pt_hnd,1)+"\n";}
};

};

class boundary_path
{
public:
unsigned int b_count;
vector<BP_polyline> polyline;
AnsiString dxf_ent;
boundary_path()
{b_count=0;};

void AddPolyLineBP(LWPOLYLINE &Polyline,unsigned short Flags)
{
BP_polyline pl;
pl.Create(Polyline,Flags);
polyline.push_back(pl);
b_count++;

};

void make_dxf_groups()
{
dxf_ent="";
for (unsigned int i=0;i<polyline.size();i++)
  {polyline[i].make_dxf_groups();
   dxf_ent=dxf_ent+polyline[i].dxf_ent;
  }

};
void Clear(void)
{
polyline.clear();b_count=0;
} ;

};




class HATCH
{
public:
ent_params params;
unsigned int handle;//5
AnsiString dxf_ent;
vertex elev_point;
vertex extr_dir;//210 220 230
//AnsiString pattern_name;//2
bool fil_solid;//70
bool assoc;//71
int boundary_path_num;//91
boundary_path boundaries;//
unsigned short hatch_style;//75
unsigned short pattern_type;//76
float pattern_angle; //52
float pattern_scale; //41
bool pattern_double;//77
//78 pat defs line num
pattern_data  pattern;
//98 1 10 0.0 20 0.0

HATCH (unsigned int hnd)
{
handle=hnd;assoc=false;pattern_angle=0.0f;pattern_scale=1.0f;
};
HATCH ()
{
assoc=false;
}

void SetPatternData(pattern_data &pat)
{
pattern.name=pat.name;
pattern.pat_lines.clear();
for(unsigned int i=0;i<pat.pat_lines.size();i++)
{pattern.pat_lines.push_back(pat.pat_lines[i]);
}

};

void AddBoundaryPath(LWPOLYLINE &polyline,unsigned short flags)
{
boundaries.AddPolyLineBP(polyline,flags);
};

void make_dxf_groups()
{

 pattern.SetAngleAndScale(pattern_angle,pattern_scale);
 dxf_ent="0\nHATCH\n5\n"+IntToHex((int)handle,1)+"\n";
 //params.make_dxf_groups();
 dxf_ent=dxf_ent+"100\nAcDbEntity\n8\n"+params.layer_name+"\n62\n"+IntToStr(params.color)+"\n370\n"+IntToStr(params.line_weight)+"\n";
 dxf_ent=dxf_ent+"100\nAcDbHatch\n10\n0.0\n20\n0.0\n30\n0.0\n210\n0\n220\n0\n230\n1\n";
 dxf_ent=dxf_ent+"2\n"+pattern.name+"\n70\n"+IntToStr(fil_solid)+"\n71\n"+IntToStr(assoc)+"\n91\n"+IntToStr(boundaries.b_count)+"\n";
 boundaries.make_dxf_groups();
 dxf_ent=dxf_ent+boundaries.dxf_ent;
 if(fil_solid==false)
 {
 dxf_ent=dxf_ent+"75\n0\n76\n1\n52\n"+FloatToStrF(pattern_angle,ffGeneral,5,5)+"\n41\n"+FloatToStrF(pattern_scale,ffGeneral,5,5)+"\n77\n0\n78\n"+IntToStr(pattern.pat_lines.size())+"\n";
 pattern.make_dxf_groups();
 dxf_ent=dxf_ent+pattern.dxf_ent+"98\n1\n10\n0\n20\n0\n";
 }
 else
 {
 dxf_ent=dxf_ent+"75\n0\n76\n1\n98\n1\n10\n0\n20\n0\n";

 }



};


};







#endif
 