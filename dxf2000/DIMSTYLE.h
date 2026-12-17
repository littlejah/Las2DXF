#ifndef DIMSTYLE_CLASS
#define DIMSTILE_CLASS
class DIMSTYLE
{
public:
AnsiString dxf_ent;
//
void make_dxf_groups(AnsiString &result)
{
result="";
dxf_ent=result;

};

void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};
DIMSTYLE() {};




};

#endif
