//---------------------------------------------------------------------------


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
well=new WellInfo();
v_scale=10;
DecimalSeparator='.';
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button_OpenFileClick(TObject *Sender)
{
if (OpenDialog1->Execute())
        {
        Label_FileName->Caption=OpenDialog1->FileName;
        ReadLASProject(OpenDialog1->FileName);
        }
}
//---------------------------------------------------------------------------

void TForm1::ReadLASProject (AnsiString &filename)
{
TStringList *input = new TStringList();
input->LoadFromFile(filename);
delete well;
well=new WellInfo();
unsigned int state=0;//0-undef/1-virsion info/2-well info/3-curve info/4-additional info/5 - ascii log data
for (unsigned int i=0;i<input->Count;i++)
        {
        AnsiString tstr;
        tstr= input->Strings[i].LowerCase();
        if(tstr.AnsiPos("#")==1)
                {
                continue;
                }
        if(tstr.AnsiPos("~version")==1)
                {
                 state=1;
                 continue;
                }
        if(tstr.AnsiPos("~well")==1)
                {
                 state=2;
                 continue;
                }

        if(tstr.AnsiPos("~curve")==1)
                {
                 state=3;
                 continue;
                }
        if(tstr.AnsiPos("~parameter")==1)
                {
                 state=4;
                 continue;
                }
        if(tstr.AnsiPos("~other")==1)
                {
                 state=5;
                 continue;
                }
        if(tstr.AnsiPos("~ascii")==1)
                {
                 state=6;
                 continue;
                }
        if(state==1||state==2||state==4||state==5)
                {
                well->AddData(input->Strings[i]);
                }
        if(state==3)
                {
                well->AddCurve(input->Strings[i]);
                }
        if(state==6)
                {
                well->FillCurves(input->Strings[i]);
                }


        }
well->FitCurves(200);
FillForm();
}
 void TForm1::FillForm ()
 {
 WellDataGrid->RowCount=well->Data.size();
 for (int i=0;i<WellDataGrid->RowCount;i++)
        {
        WellDataGrid->Cells[0][i]=well->Data[i].field_name;
        WellDataGrid->Cells[1][i]=well->Data[i].field_meas;
        WellDataGrid->Cells[2][i]=well->Data[i].field_value;
        WellDataGrid->Cells[3][i]=well->Data[i].field_description;
        }
 CurveGrid->RowCount=well->Curves.size()+1;
 CurveGrid->Cells[0][0]="Имя";
 CurveGrid->Cells[1][0]="Ед.Изм.";
 CurveGrid->Cells[2][0]="Смещение";
 CurveGrid->Cells[3][0]="Масштаб. ФЕ/см";
 for (int i=0;i<well->Curves.size();i++)
        {
        CurveGrid->Cells[0][i+1]=well->Curves[i].Name;
        CurveGrid->Cells[1][i+1]=well->Curves[i].Meas;
        CurveGrid->Cells[2][i+1]=well->Curves[i].offset;
        CurveGrid->Cells[3][i+1]=well->Curves[i].fscale;
        }
 CurveDataGrid->ColCount=well->Curves.size();
 CurveDataGrid->RowCount=well->Curves[0].Data.size();
 for (int i=0;i<well->Curves.size();i++)
        {
        CurveDataGrid->Cells[i][0]=well->Curves[i].Name;
        for (int j=0;j<well->Curves[i].Data.size();j++)
                {
                if (well->Curves[i].Data[j].is_null)
                        {
                        CurveDataGrid->Cells[i][j+1]="NULL";
                        }
                else
                        {
                        CurveDataGrid->Cells[i][j+1]=well->Curves[i].Data[j].value;
                        }

                }
        }


 }



void __fastcall TForm1::CurveGridExit(TObject *Sender)
{
for (int i=0;i<CurveGrid->RowCount-1;i++)
        {
         try
                {
                well->Curves[i].Name=CurveGrid->Cells[0][i+1] ;
                well->Curves[i].Meas=CurveGrid->Cells[1][i+1];
                well->Curves[i].offset=CurveGrid->Cells[2][i+1].ToDouble();
                well->Curves[i].fscale=CurveGrid->Cells[3][i+1].ToDouble();

                }
         catch (...)
                {
                 continue;
                }


        }
FillForm();
}
//---------------------------------------------------------------------------



void __fastcall TForm1::DXF_exportbuttClick(TObject *Sender)
{
if (VScale_box->ItemIndex==0)v_scale=20;
if (VScale_box->ItemIndex==1)v_scale=10;
if (VScale_box->ItemIndex==2)v_scale=5;
if (VScale_box->ItemIndex==3)v_scale=2;
if (VScale_box->ItemIndex==4)v_scale=1;
if (VScale_box->ItemIndex==5)v_scale=0.5;
if (VScale_box->ItemIndex==6)v_scale=0.2;
AnsiString filename;
if (!SaveDialog1->Execute())return;
filename=SaveDialog1->FileName;
R14DXF dxf;
dxf.CreateDefault();
vector<float> pt;pt.push_back(1);pt.push_back(-1);
dxf.AddLTYPETableRecord("DASH_","- - -",64,pt);
dxf.AddLAYERtableRecord("Пикет","ByLayer",3,0.2,0);
dxf.AddLAYERtableRecord("Отметка","ByLayer",3,0.2,0);
dxf.AddLAYERtableRecord("Расстояние","ByLayer",3,0.2,0);
dxf.AddLAYERtableRecord("COL","ByLayer",3,0.2,0);
dxf.AddSTYLEtableRecord("STANDART",64,2,0.9,10,0,2,"TXT","");
dxf.AddSTYLEtableRecord("eskd",64,2,0.9,10,0,2,"eskd.shx","");
LWPOLYLINE polyline;
polyline.params.layer_name="0";
// отрисовка кривых
for (int i=0;i<well->Curves.size();i++)
        {
        polyline.params.color=i;
        for (int j=0;j<well->Curves[i].Data.size();j++)
                {
                if (well->Curves[i].Data[j].is_null)continue;
                double deep=well->Curves[i].Data[j].deep;
                double value=well->Curves[i].Data[j].value;
                polyline.AddVertex(well->Curves[i].offset+value*well->Curves[i].fscale,-deep*v_scale,0,0,0);
                }
        dxf.Add(polyline);
        polyline.Clear();
        }

// определение MAX MIN глубин
double max_deep=-1000;
double min_deep=1000;
for (int i=0;i<well->Curves[0].Data.size();i++)
        {
        if (max_deep<well->Curves[0].Data[i].deep)max_deep=well->Curves[0].Data[i].deep;
        if (min_deep>well->Curves[0].Data[i].deep)min_deep=well->Curves[0].Data[i].deep;
        }
// отрисовка мин макс и ноль
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.line_type="ByLayer";
line.params.line_weight=0.3;
line.params.color=0;
line.Set(0,-min_deep*v_scale,200,-min_deep*v_scale);dxf.Add(line);
line.Set(0,-max_deep*v_scale,200,-max_deep*v_scale);dxf.Add(line);
line.Set(0,0,200,0);dxf.Add(line);
STEXT text(vertex(0,0)," ","eskd",GA_RIGHT,VA_MIDDLE ,0,10,2.0,"",0);
text.Set(0,-min_deep*v_scale,min_deep);dxf.Add(text);
text.Set(0,-max_deep*v_scale,max_deep);dxf.Add(text);
//отрисовка смещений
text.galign=GA_LEFT;
text.valign=VA_MIDDLE;
text.rotation_angle=90;
line.params.layer_name="0";
line.params.line_type="DASH_";
for (int i=0;i<well->Curves.size();i++)
        {
        line.params.color=i;
        text.params.color=i;
        line.Set(well->Curves[i].offset/*well->Curves[i].fscale*/,-min_deep*v_scale,well->Curves[i].offset/*well->Curves[i].fscale*/,-max_deep*v_scale);
        dxf.Add(line);
        text.Set(well->Curves[i].offset/*well->Curves[i].fscale*/,-min_deep*v_scale,well->Curves[i].offset*well->Curves[i].fscale);
        dxf.Add(text);

        }

//отрисовка вертикальной шкалы
text.galign=GA_RIGHT;
text.rotation_angle=0;
text.params.color=0;
line.params.color=0;
line.params.line_weight=0;
double deep_step=10/v_scale;

for (double i=0;i<max_deep;i=i+deep_step)
        {
        text.Set(0,-i*v_scale,i);dxf.Add(text);
        line.Set(0,-i*v_scale,200,-i*v_scale);dxf.Add(line);
        }
for (double i=0;i>min_deep;i=i-deep_step)
        {
        text.Set(0,-i*v_scale,i*deep_step);dxf.Add(text);
        line.Set(0,-i*v_scale,200,-i*v_scale);dxf.Add(line);
        }

//отрисовка горизонтальной шкалы
for (int i=0;i<=200;i=i+10)
        {
         line.Set(i,-min_deep*v_scale,i,-max_deep*v_scale);
        dxf.Add(line);
        }
//отрисовка у о
text.galign=GA_LEFT;
for (int i=0;i<well->Curves.size();i++)
        {
        line.params.line_type="ByLayer";
        line.params.color=i;
        line.Set(0,-min_deep*v_scale+10*well->Curves.size()-i*10-5,20,-min_deep*v_scale+10*well->Curves.size()-i*10-5);dxf.Add(line);
        text.Set(25,-min_deep*v_scale+10*well->Curves.size()-i*10-5,well->Curves[i].Name+" масштаб:"+well->Curves[i].fscale+" ФЕ/См."); dxf.Add(text);
        }

 dxf.Write(filename+".dxf");

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
for (int i=0;i<well->Curves.size();i++)
        {
                for(int j=0;j<well->Curves[i].Data.size();j++)
                        {
                        well->Curves[i].Data[j].deep=-well->Curves[i].Data[j].deep;

                        }
        }
FillForm();
}
//---------------------------------------------------------------------------

