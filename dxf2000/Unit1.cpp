//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button1Click(TObject *Sender)
{
DecimalSeparator='.';
int a;
a=StrToInt(Edit1->Text);
 Memo1->Lines->Add(IntToHex(a,1));
  dxf.CreateDefault();
 vector<float> pt;pt.push_back(1);pt.push_back(-1);
 dxf.AddLTYPETableRecord("DASH_","- - -",64,pt);
 dxf.AddLAYERtableRecord("test","DASH_",3,0.2,0);
 dxf.AddSTYLEtableRecord("STANDART",64,2,0.75,1,0,2,"TXT","");
 LWPOLYLINE polyline;
 polyline.params.layer_name="test";
 polyline.params.line_type="DASH_";
 polyline.params.color=0;
 polyline.params.line_weight=-3;
 polyline.params.line_type_scale=0.5;
 polyline.data.push_back(pl_vertex(0,0,0.5,0.5,0));
 polyline.data.push_back(pl_vertex(0,20,1,1,0));
 polyline.data.push_back(pl_vertex(20,20,1,1,0));
 polyline.data.push_back(pl_vertex(20,0,1,1,0));
 //polyline.data.push_back(pl_vertex(20,20,1,1,-1));
 polyline.flags=1;
 polyline.constant_width=1;
 dxf.Add(polyline);
 HATCH hatch;
 hatch.params.set(polyline.params);
 hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);
 pattern_data pattern;
 pattern.name="ARGILIT";
 vector<float> p_data;p_data.clear();
 pattern.pat_lines.push_back(pattern_line(0.0f,vertex(0,4),vertex(0,8),p_data));
 p_data.push_back(4);p_data.push_back(-7.3137);
 pattern.pat_lines.push_back(pattern_line(135.0f,vertex(5.4142,2.5858),vertex(0,11.3138),p_data));
 hatch.SetPatternData(pattern);
 hatch.pattern_angle=45;hatch.pattern_scale=0.2;
 hatch.fil_solid=false;

 polyline.data.clear();
 polyline.data.push_back(pl_vertex(5,5,1,1,0));
 polyline.data.push_back(pl_vertex(5,10,1,1,0));
 polyline.data.push_back(pl_vertex(10,10,1,1,0));
 polyline.data.push_back(pl_vertex(10,5,1,1,0));
 dxf.Add(polyline);
 hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL|BP_OUTERMOST);
 polyline.data.clear();
 polyline.data.push_back(pl_vertex(10,10,1,1,0));
 polyline.data.push_back(pl_vertex(10,15,1,1,0));
 polyline.data.push_back(pl_vertex(15,15,1,1,0));
 polyline.data.push_back(pl_vertex(15,10,1,1,0));
 hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL|BP_OUTERMOST);
 dxf.Add(hatch);
 hatch.boundaries.Clear();
 hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);
 hatch.pattern.name="SOLID";
 hatch.fil_solid=true;
 dxf.Add(hatch);
 STEXT text(vertex(0,0),"”гол1","STANDART",GA_RIGHT,VA_TOP,15,20,2.5,"",0);
 text.params.set(polyline.params);
 dxf.Add(text);
 text.text="”гол2";text.insert_point.x=20;text.insert_point.y=20;
 text.tg_flags=TG_MIRRORY;
 text.galign=GA_LEFT;text.valign=VA_BOTTOM;
 dxf.Add(text);
 LINE line(vertex(0,0),vertex(40,40));
 line.params.color=7;
 dxf.Add(line);
 dxf.make_dxf_group();
 
 Memo1->Lines->Add(dxf.dxf_ent);
}
//---------------------------------------------------------------------------
