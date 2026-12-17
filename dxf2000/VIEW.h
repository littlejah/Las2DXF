#ifndef VIEW_CLASS
#define VIEW_CLASS
class VIEW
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
VIEW() {};




};

#endif

 