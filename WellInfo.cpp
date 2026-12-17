//---------------------------------------------------------------------------


#pragma hdrstop

#include "WellInfo.h"

//---------------------------------------------------------------------------

WellInfo::WellInfo()
{
Data.clear();
}
InformationData &WellInfo::operator [](unsigned int index){return Data[index];};

void WellInfo::AddData (AnsiString &logline)
{
InformationData tempData;
int name_end=logline.AnsiPos(".") ;
int value_end=logline.AnsiPos(":") ;
tempData.field_name=logline.SubString(0,name_end-1).Trim();
tempData.field_meas=logline.SubString(name_end+1,8).Trim();
tempData.field_value=logline.SubString(name_end+9,value_end-name_end-9).Trim();
tempData.field_description=logline.SubString(value_end+1,35).Trim();
Data.push_back(tempData);
}

void WellInfo::AddCurve (AnsiString &logline)
{
CurveData tempCurve;
tempCurve.Name=logline.SubString(0,8).Trim();
tempCurve.Meas=logline.SubString(10,8).Trim();
Curves.push_back(tempCurve);
}

void WellInfo::FillCurves (AnsiString &logline)
{
double null_value;
double temp_deep,temp_value;
for(unsigned int i=0;i<Data.size();i++)
        {
        if (Data[i].field_name=="NULL")
                {
                null_value=Data[i].field_value.ToDouble();
                }
        }
TStringList *iList=new TStringList;
iList->Delimiter=' ';
iList->DelimitedText=logline;
if(iList->Count==0){
delete iList;
return;
}
//for (int i=0;i<iList->Count;i++)
//{
//MessageBoxA(Application->Handle,iList->Strings[i].c_str(),"*",0);
//}
for (unsigned int i=0;i<Curves.size();i++)
{
temp_deep=iList->Strings[0].Trim().ToDouble();
temp_value=iList->Strings[i].Trim().ToDouble();
if (temp_value!=null_value)
                {
                Curves[i].AddPoint(temp_deep,temp_value,false);
                }
                else
                {
                Curves[i].AddPoint(temp_deep,temp_value,true);
                }
}

delete iList;
/*for (unsigned int i=0;i<Curves.size();i++)
        {
        temp_deep=logline.SubString(0,11).Trim().ToDouble();
        temp_value=logline.SubString(i*11,11).Trim().ToDouble();
        if (temp_value!=null_value)
                {
                Curves[i].AddPoint(temp_deep,temp_value,false);
                }
                else
                {
                Curves[i].AddPoint(temp_deep,temp_value,true);
                }

        }
*/

}

void WellInfo::FitCurves  (double plotwidth)
{
for(int i=0; i<Curves.size();i++)Curves[i].FitCurve(plotwidth);


}


#pragma package(smart_init)


