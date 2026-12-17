#ifndef DXFGRH
#define DXFGRH
#include <vector.h>
#include <math.h>
#include <iostream.h>
#include <fstream>

//DecimalSeparator='.';

class vertex
{
public:
double x;
double y;
vertex(double x1,double y1)
{
x=x1;y=y1;
};
vertex(void)
{ };
};

class VERTEX
{
public:
vertex p;
double start_width;
double end_width;
bool bugle;
short flags;
short color_idx;
short line_scale;
AnsiString line_type;
AnsiString layer_name;
AnsiString DXF_ent;

VERTEX(vertex vx,double StartWidth,double EndWidth,bool Bugle,short Flags,short Color,short Line_Scale,AnsiString LineType,AnsiString LayerName)
{p.x=vx.x;
p.y=vx.y;
start_width=StartWidth;
end_width=EndWidth;
bugle=Bugle;
flags=Flags;
color_idx=Color;
line_scale=Line_Scale;
line_type=LineType;
layer_name=LayerName;
};
void VERTEX_set(vertex vx,double StartWidth,double EndWidth,bool Bugle,short Flags,short Color,short Line_Scale,AnsiString LineType,AnsiString LayerName)
{p.x=vx.x;p.y=vx.y;
start_width=StartWidth;
end_width=EndWidth;
bugle=Bugle;
flags=Flags;
color_idx=Color;
line_scale=Line_Scale;
line_type=LineType;
layer_name=LayerName;
};

void make_dxf_groups(AnsiString &result)
{
result="0\nVERTEX\n8\n"+layer_name+"\n6\n"+line_type+"\n";
result=result+"10\n"+FloatToStrF(p.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(p.y,ffGeneral,5,10)+"\n30\n0.0\n";
DXF_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};

};
class SEQEND
{
public:
AnsiString line_type;
AnsiString layer_name;
AnsiString DXF_ent;
SEQEND(AnsiString LayerName,AnsiString LineType)
{line_type=LineType;layer_name=LayerName;};
void make_dxf_groups(AnsiString &result)
{
result="0\nSEQEND\n8\n"+layer_name+"\n6\n"+line_type+"\n";
DXF_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};

};

class POLYLINE
{
public:
vector<VERTEX> data;
short color_idx;
short flags;
short line_scale;
short fit;
double start_width;
double end_width;
bool bugle;
AnsiString line_type;
AnsiString layer_name;
AnsiString DXF_ent;
POLYLINE(double StartWidth,double EndWidth,short Fit,short Flags,short Color,short Line_Scale,AnsiString LineType,AnsiString LayerName)
{
color_idx=Color;
flags=Flags;
line_scale=Line_Scale;
line_type=LineType;
fit=Fit;
start_width=StartWidth;
end_width=EndWidth;
layer_name=LayerName;


};
void POLYLINE_set(double StartWidth,double EndWidth,short Fit,short Flags,short Color,short Line_Scale,AnsiString LineType,AnsiString LayerName)
{
color_idx=Color;
flags=Flags;
line_scale=Line_Scale;
line_type=LineType;
fit=Fit;
start_width=StartWidth;
end_width=EndWidth;
layer_name=LayerName;
};
void add_vertex(vertex &vx)
{
data.push_back(VERTEX(vx,start_width,end_width,true,0,color_idx,line_scale,line_type,layer_name));
};

void make_dxf_groups(AnsiString &result)
{
result="0\nPOLYLINE\n66\n1\n10\n0.0\n20\n0.0\n30\n0.0\n8\n"+layer_name+"\n6\n"+line_type+"\n62\n"+AnsiString(color_idx)+"\n70\n"+AnsiString(flags)+"\n40\n"+FloatToStrF(start_width,ffGeneral,5,10)+"\n41\n"+FloatToStrF(end_width,ffGeneral,5,10)+"\n75\n"+AnsiString(fit)+"\n";
for(unsigned int i=0;i<data.size();i++)
{
data[i].make_dxf_groups();
result=result+data[i].DXF_ent;
}
SEQEND seqend(layer_name,line_type);
seqend.make_dxf_groups();
result=result+seqend.DXF_ent;
DXF_ent=result;

//result=result+"11\n"+FloatToStrF(p2.x,ffGeneral,5,10)+"\n21\n"+FloatToStrF(p2.y,ffGeneral,5,10)+"\n31\n0.0\n";

} ;
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};

};



class LINE
{
public:
vertex p1;
vertex p2;
short color_idx;
short line_scale;
AnsiString line_type;
AnsiString layer_name;
AnsiString DXF_ent;
LINE(vertex t1,vertex t2,AnsiString l_name,AnsiString ln_type,short color,short lscale)
{
p1.x=t1.x;p1.y=t1.y;
p2.x=t2.x;p2.y=t2.y;
layer_name=l_name;
line_type=ln_type;
color_idx=color;
line_scale=lscale;
};
void LINE_set(vertex t1,vertex t2,AnsiString l_name,AnsiString ln_type,short color,short lscale)
{
p1.x=t1.x;p1.y=t1.y;
p2.x=t2.x;p2.y=t2.y;
layer_name=l_name;
line_type=ln_type;
color_idx=color;
line_scale=lscale;
};
void make_dxf_groups(AnsiString &result)
{

result="0\nLINE\n8\n"+layer_name+"\n6\n"+line_type+"\n62\n"+AnsiString(color_idx)+"\n";
result=result+"10\n"+FloatToStrF(p1.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(p1.y,ffGeneral,5,10)+"\n30\n0.0\n";
result=result+"11\n"+FloatToStrF(p2.x,ffGeneral,5,10)+"\n21\n"+FloatToStrF(p2.y,ffGeneral,5,10)+"\n31\n0.0\n";
DXF_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};


};

class circle
{
vertex center;
double radius;
short color_idx;
short line_scale;
short line_type;
};

class STEXT
{
public:
vertex insert_point;
AnsiString text;
short galign;
short valign;
double heigth;
double rotation_angle;
AnsiString style;
AnsiString layer_name;
short color_idx;

AnsiString DXF_ent;
STEXT(vertex in_p,AnsiString txt,AnsiString stl,short galgn,short valgn,double rot_angle,double h,AnsiString l_name,short color)
{
layer_name=l_name;color_idx=color;
insert_point.x=in_p.x;insert_point.y=in_p.y;
galign=galgn;valign=valgn;
heigth=h;
style=stl;
text=txt;
rotation_angle=rot_angle;
};

void STEXT_set(vertex in_p,AnsiString txt,short galgn,short valgn,int h)
{
insert_point.x=in_p.x;insert_point.y=in_p.y;
galign=galgn;valign=valgn;
heigth=h;
style="STANDART";
text=txt;
};

void make_dxf_groups(AnsiString &result)
{
result="0\nTEXT\n8\n"+layer_name+"\n62\n"+AnsiString(color_idx)+"\n";

result=result+"10\n"+FloatToStrF(insert_point.x,ffGeneral,5,10)+"\n20\n"+FloatToStrF(insert_point.y,ffGeneral,5,10)+"\n30\n0.0\n";
result=result+"11\n"+FloatToStrF(insert_point.x,ffGeneral,5,10)+"\n21\n"+FloatToStrF(insert_point.y,ffGeneral,5,10)+"\n31\n0.0\n";
result=result+"40\n"+FloatToStrF(heigth,ffGeneral,5,10)+"\n1\n"+text+"\n50\n"+FloatToStrF(rotation_angle,ffGeneral,5,10)+"\n";

//result=result+"10\n"+FormatFloat("00000000.0000000",insert_point.x)+"\n20\n"+FloatToStrF(insert_point.y,ffGeneral,5,10)+"\n30\n0.0\n";
//result=result+"40\n"+FloatToStrF(heigth,ffGeneral,5,10)+"\n1\n"+text+"\n50\n"+FloatToStrF(rotation_angle,ffGeneral,5,10)+"\n";

result=result+"7\n"+style+"\n72\n"+AnsiString(galign)+"\n73\n"+AnsiString(valign)+"\n";
DXF_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);
};

};

class LAYER
{
public:
AnsiString l_name;
AnsiString lstyle;
int color_num;
unsigned short flags;
AnsiString DXF_ent;

void make_dxf_groups(AnsiString &result)
{
result="0\nLAYER\n2\n"+l_name+"\n70\n"+AnsiString(flags)+"\n62\n "+AnsiString(color_num)+"\n6\n"+lstyle+"\n";
DXF_ent=result;
};

void make_dxf_groups()
{
AnsiString result;
result="0\nLAYER\n2\n"+l_name+"\n70\n"+AnsiString(flags)+"\n62\n"+AnsiString(color_num)+"\n6\n"+lstyle+"\n";
DXF_ent=result;
};



LAYER(AnsiString name,AnsiString linestyle,int color,unsigned short fl)
{
l_name=name;lstyle=linestyle;color_num=color;flags=fl;
};

LAYER_set(AnsiString name,AnsiString linestyle,int color,unsigned short fl)
{
l_name=name;lstyle=linestyle;color_num=color;flags=fl;
};

};

class LTYPE
{
public:
AnsiString name;
AnsiString descriptive_text;
unsigned short flags;
int el_num;
float pat_length;
vector<float> pattern;
AnsiString DXF_ent;


LTYPE(AnsiString nm,AnsiString d_text,unsigned short fl,vector<float>pat)
{
el_num=pat.size();
if(el_num==1)el_num=0;
pat_length=0;
for(int i=0;i<el_num;i++){pat_length=pat_length+fabs(pat[i]);pattern.push_back(pat[i]);}
name=nm;descriptive_text=d_text;flags=fl;

};
void LTYPE_set(AnsiString nm,AnsiString d_text,unsigned short fl,vector<float>pat)
{
el_num=pat.size();
if(el_num==1)el_num=0;
pat_length=0;
for(int i=0;i<el_num;i++){pat_length=pat_length+fabs(pat[i]);pattern.push_back(pat[i]);}
name=nm;descriptive_text=d_text;flags=fl;

};


void make_dxf_groups(AnsiString &result)
{
result="0\nLTYPE\n2\n"+name+"\n70\n"+AnsiString(flags)+"\n3\n"+descriptive_text+"\n72\n65\n";
result=result+"73\n"+AnsiString(el_num)+"\n40\n"+AnsiString(pat_length)+"\n";
for(int i=0;i<el_num;i++)result=result+"49\n"+AnsiString(pattern[i])+"\n";
DXF_ent=result;

}  ;

void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};

};




class STYLE
{
public:
AnsiString name;  //2
unsigned short flags; //70
float fixed_h;//40
float width_factor;//41
float oangle;//50
unsigned short tgflags;//71
float lh_used;//42
AnsiString font; //3
AnsiString bigfont;//4
AnsiString DXF_ent;


STYLE(AnsiString nm,unsigned short fl,float f_h,float w_f,float oa,unsigned short tgflgs,float lh_u,AnsiString fnt,AnsiString bigfnt)
{
name=nm;flags=fl;fixed_h=f_h;width_factor=w_f;oangle=oa;tgflags=tgflgs;lh_used=lh_u;font=fnt;bigfont=bigfnt;
};

STYLE_set(AnsiString nm,unsigned short fl,float f_h,float w_f,float oa,unsigned short tgflgs,float lh_u,AnsiString fnt,AnsiString bigfnt)
{
name=nm;flags=fl;fixed_h=f_h;width_factor=w_f;oangle=oa;tgflags=tgflgs;lh_used=lh_u;font=fnt;bigfont=bigfnt;
};


void make_dxf_groups(AnsiString &result)
{
result="0\nSTYLE\n2\n"+name+"\n70\n"+AnsiString(flags)+"\n40\n"+AnsiString(fixed_h)+"\n41\n"+AnsiString(width_factor);
result=result+"\n50\n"+AnsiString(oangle)+"\n71\n"+AnsiString(tgflags)+"\n42\n"+AnsiString(lh_used)+"\n3\n"+font+"\n4\n"+bigfont+"\n";
DXF_ent=result;
}  ;
void make_dxf_groups()
{
AnsiString result;
result=" 0\nSTYLE\n2\n"+name+"\n70 \n"+AnsiString(flags)+"\n40\n"+AnsiString(fixed_h)+"\n41\n"+AnsiString(width_factor);
result=result+"\n50\n"+AnsiString(oangle)+"\n71\n"+AnsiString(tgflags)+"\n42\n"+AnsiString(lh_used)+"\n3\n"+font+"\n4\n"+bigfont+"\n";
DXF_ent=result;
} ;

};














class SECTION_TABLES
{
public:
vector<LTYPE> ltype;
vector<LAYER> layer;
vector<STYLE> style;

AnsiString dxf_ent;

void MakeSection(void)
{
dxf_ent="0\nSECTION\n2\nTABLES\n";
//dxf_ent=dxf_ent+"0\nTABLE\n2\nAPPID\n5\n9\n100\nAcDbSymbolTable\n70\n3\n0\nAPPID\n5\n12\n100\nAcDbSymbolTableRecord\n100\nAcDbRegAppTableRecord\n2\nACAD\n70\n0\n0\nAPPID\n5\n9E\n100\nAcDbSymbolTableRecord\n100\nAcDbRegAppTableRecord\n2\nACAD_PSEXT\n70\n0\n0\nAPPID\n5\n112\n100\nAcDbSymbolTableRecord\n100\nAcDbRegAppTableRecord\n2\nACAD_EXEMPT_FROM_CAD_STANDARDS\n70\n0\n0\nENDTAB\n";
//section LTYPE
dxf_ent=dxf_ent+"0\nTABLE\n2\nLTYPE\n70\n"+ltype.size()+"\n";
for (unsigned int i=0;i<ltype.size();i++)
        {ltype[i].make_dxf_groups();
         dxf_ent=dxf_ent+ltype[i].DXF_ent;
        };
dxf_ent=dxf_ent+"0\nENDTAB\n";
dxf_ent=dxf_ent+"0\nTABLE\n2\nLAYER\n70\n"+layer.size()+"\n";
for (unsigned int i=0;i<layer.size();i++)
        {layer[i].make_dxf_groups();
         dxf_ent=dxf_ent+layer[i].DXF_ent;
        };
dxf_ent=dxf_ent+"0\nENDTAB\n";
dxf_ent=dxf_ent+"0\nTABLE\n2\nSTYLE\n70\n"+style.size()+"\n";
for (unsigned int i=0;i<style.size();i++)
        {style[i].make_dxf_groups();
         dxf_ent=dxf_ent+style[i].DXF_ent;
        };
dxf_ent=dxf_ent+"0\nENDTAB\n";
dxf_ent=dxf_ent+"0\nENDSEC\n";
};


};


class SECTION_HEADER
{
public:
vertex extmin;
vertex extmax;
AnsiString dxf_ent;
HEADER()
{extmin=vertex(0,0);extmax=vertex(100,100);
}
HEADER(vertex min,vertex max)
{
extmin.x=min.x; extmin.y=min.y;
extmax.x=max.x; extmax.y=max.y;
};
void MakeSection(void)
{
dxf_ent="0\nSECTION\n2\nHEADER\n9\n$COORDS\n70\n1\n";
dxf_ent=dxf_ent+"9\n$LIMMIN\n"+"10\n"+AnsiString(extmin.x)+"\n20\n"+AnsiString(extmin.y)+"\n";
dxf_ent=dxf_ent+"9\n$LIMMAX\n"+"10\n"+AnsiString(extmax.x)+"\n20\n"+AnsiString(extmax.y)+"\n";
dxf_ent=dxf_ent+"9\n$LTSCALE\n40\n1.0\n0\nENDSEC\n";
};

} ;

class ENTITIES
{
public:
vector<LINE> lines;
vector<STEXT> txts;
vector<POLYLINE> plines;
AnsiString dxf_ent;
void Add(STEXT &txt)
{txts.push_back(txt);};
void Add(LINE &line)
{lines.push_back(line);};
void Add(POLYLINE &polyline)
{plines.push_back(polyline);};
void make_dxf_groups(AnsiString &result)
{

for(unsigned int i=0;i<lines.size();i++)
 {lines[i].make_dxf_groups();
 result=result+lines[i].DXF_ent;
 }
for(unsigned int i=0;i<txts.size();i++)
 {txts[i].make_dxf_groups();
 result=result+txts[i].DXF_ent;
 }
for(unsigned int i=0;i<plines.size();i++)
 {plines[i].make_dxf_groups();
 result=result+plines[i].DXF_ent;
 }
dxf_ent=result;
};
void make_dxf_groups(void)
{
AnsiString result;
make_dxf_groups(result);

};

} ;

class SECTION_ENTITIES
{
public:
ENTITIES entities;
AnsiString dxf_ent;
void MakeSection(void)
{
entities.make_dxf_groups();
dxf_ent="0\nSECTION\n2\nENTITIES\n";
dxf_ent=dxf_ent+entities.dxf_ent;
dxf_ent=dxf_ent+"0\nENDSEC\n";
};
void Add_Line(LINE &line){entities.Add(line);};
void Add_PLine(POLYLINE &polyline){entities.Add(polyline);};
void Add_Text(STEXT &txt){entities.Add(txt);};
};

class BLOCK
{
public:
vector<ENTITIES> entities;
AnsiString name;
vertex ins_point;
AnsiString dxf_ent;
void make_dxf_group(AnsiString &result)
{
};
void make_dxf_group(void)
{
AnsiString result;
make_dxf_group(result);
};


};



class SECTION_BLOCKS
{
public:
vector<BLOCK> blocks;
AnsiString dxf_ent;
void MakeSection(void)
{
dxf_ent="0\nSECTION\n2\nBLOCKS\n";
for(unsigned int i;i<blocks.size();i++)
{
blocks[i].make_dxf_group();
dxf_ent=dxf_ent+blocks[i].dxf_ent;
}
dxf_ent=dxf_ent+"0\nENDSEC\n";
};



};






class dxf_gr
{


public:
AnsiString file_name;
SECTION_TABLES table;
SECTION_HEADER header;
SECTION_BLOCKS blocks;
SECTION_ENTITIES entities;
//vector<polyline> plines;
//vector<line> lines;
//vector<circle> circle;
//vector<text> texts;

bool dxf_write()
{
ofstream dxf(file_name.c_str());
if(dxf.is_open()==false)
{return false;}
header.MakeSection();
dxf<<header.dxf_ent.c_str();
table.MakeSection();
dxf<<table.dxf_ent.c_str();
blocks.MakeSection();
dxf<<blocks.dxf_ent.c_str();
entities.MakeSection();
dxf<<entities.dxf_ent.c_str();
dxf<<"0\nEOF";

};
dxf_gr(){};

};
#endif
