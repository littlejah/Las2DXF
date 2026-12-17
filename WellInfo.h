//---------------------------------------------------------------------------
#include <vector.h>
#include <dstring.h>
#include <vcl.h>
#ifndef WELLINFOH
#define WELLINFOH

//---------------------------------------------------------------------------
struct InformationData {AnsiString field_name, field_meas, field_value,field_description;};
struct PointData {double deep,value;bool is_null;};
class CurveData
{
public:
AnsiString Name;
AnsiString Meas;
vector<PointData> Data;
double fscale;
double offset;
double minvalue;
void AddPoint (double deep, double value, bool is_null=false)
        {
        PointData tempPoint;
        tempPoint.deep=deep;tempPoint.value=value;tempPoint.is_null=is_null;
        Data.push_back(tempPoint);
        }
void FitCurve (double plotwidth)
        {
        double max_value=-10000000, min_value=10000000;
        for (int i=0;i<Data.size();i++)
                {
                if (Data[i].is_null)continue;
                if (max_value<Data[i].value)max_value=Data[i].value;
                if (min_value>Data[i].value)min_value=Data[i].value;
                }
        offset=min_value;
        minvalue=min_value;
        if(max_value-min_value==0)
        {
        fscale=1;
        }
        else
        {
        fscale=plotwidth/(max_value-min_value);
        }
        }


} ;



class WellInfo
{
public:
WellInfo(void);
vector<InformationData> Data;
vector <CurveData> Curves;
InformationData &operator [](unsigned int index);
void AddData (AnsiString &logline);
void AddCurve (AnsiString &logline);
void FillCurves (AnsiString &logline);
void FitCurves  (double plotwidth);
};



#endif
