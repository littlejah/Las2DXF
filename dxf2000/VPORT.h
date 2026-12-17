#ifndef VPORT_CLASS
#define VPORT_CLASS
class VPORT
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
VPORT() {};




};

#endif