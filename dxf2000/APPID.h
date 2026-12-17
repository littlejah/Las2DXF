#ifndef APPID_CLASS
#define APPID_CLASS
#include <dstring.h>
class APPID
{
private:
AnsiString app_name;

unsigned short flags;
unsigned int handle;
public:
AnsiString dxf_ent;
void make_dxf_groups(AnsiString &result)
{
result="0\n\APPID\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTableRecord\n100\nAcDbRegAppTableRecord\n2\n"+app_name+"\n70\n"+IntToStr(flags)+"\n";
dxf_ent=result;

};
void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};
APPID(AnsiString Name,unsigned short Flags,unsigned int hnd)
{
app_name=Name;flags=Flags;handle=hnd;
};


};

#endif
 