class LTYPE
{
public:
AnsiString name;
AnsiString descriptive_text;
unsigned int handle;
unsigned short flags;
int el_num;
float pat_length;
vector<float> pattern;
AnsiString dxf_ent;


LTYPE(AnsiString nm,AnsiString d_text,unsigned short fl,vector<float>pat,unsigned int &hnd)
{
el_num=pat.size();
if(el_num==1)el_num=0;
pat_length=0;
for(int i=0;i<el_num;i++){pat_length=pat_length+fabs(pat[i]);pattern.push_back(pat[i]);}
name=nm;descriptive_text=d_text;flags=fl;handle=hnd;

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
result="0\nLTYPE\n5\n"+IntToHex((int)handle,1)+"\n100\nAcDbSymbolTableRecord\n100\nAcDbLinetypeTableRecord\n2\n"+name+"\n70\n"+AnsiString(flags)+"\n3\n"+descriptive_text+"\n72\n65\n";
result=result+"73\n"+AnsiString(el_num)+"\n40\n"+AnsiString(pat_length)+"\n";
for(int i=0;i<el_num;i++)result=result+"49\n"+AnsiString(pattern[i])+"\n74\n0\n";
dxf_ent=result;

}  ;

void make_dxf_groups()
{
AnsiString result;
make_dxf_groups(result);
};

};



