#ifndef SECTION_OBJECTS_CLASS
#define SECTION_OBJECTS_CLASS


class SECTION_OBJECTS
{
public:
unsigned int section_handle;
AnsiString dxf_ent;

void MakeSection(void)
{
unsigned int hnd=section_handle;
dxf_ent="0\nSECTION\n2\nOBJECTS\n0\nDICTIONARY\n5\n"+IntToHex((int)hnd,1)+"\n330\n0\n100\nAcDbDictionary\n281\n1\n3\nACAD_GROUP\n350\n";
dxf_ent=dxf_ent+IntToHex((int)(hnd+1),1)+"\n3\nACAD_MLINESTYLE\n350\n"+IntToHex((int)(hnd+3),1)+"\n3\nACAD_PLOTSETTINGS\n350\n"+IntToHex((int)(hnd+4),1)+"\n3\nACAD_PLOTSTYLENAME\n350\n";
dxf_ent=dxf_ent+IntToHex((int)hnd+5,1)+"\n0\nDICTIONARY\n5\n"+IntToHex((int)(hnd+1),1)+"\n330\n"+ IntToHex((int)hnd+1,1)+"\n100\nAcDbDictionary\n281\n1\n0\nDICTIONARY\n5\n";
dxf_ent=dxf_ent+IntToHex((int)hnd+3,1)+"\n330\n"+IntToHex((int)hnd,1)+"\n100\nAcDbDictionary\n281\n1\n0\nDICTIONARY\n5\n"+IntToHex((int)(hnd+4),1)+"\n102\n{ACAD_REACTORS\n330\n"+IntToHex((int)hnd,0)+"\n102\n}\n330\n"+IntToHex((int)hnd,1);
dxf_ent=dxf_ent+"\n100\nAcDbDictionary\n281\n1\n0\nACDBDICTIONARYWDFLT\n5\n"+IntToHex((int)(hnd+5),1)+"\n102\n{ACAD_REACTORS\n330\n"+IntToHex((int)hnd,1)+"\n102\n}\n330\n"+IntToHex((int)hnd,1)+"\n100\nAcDbDictionary\n281\n1\n3\nNormal\n350\n"+IntToHex((int)(hnd+6),1);
dxf_ent=dxf_ent+"\n100\nAcDbDictionaryWithDefault\n340\n"+IntToHex((int)(hnd+6),1)+"\n0\nACDBPLACEHOLDER\n5\n"+IntToHex((int)(hnd+6),1);
dxf_ent=dxf_ent+"\n102\n{ACAD_REACTORS\n330\n"+IntToHex((int)(hnd+5),1)+"\n102\n}\n330\n"+IntToHex((int)(hnd+5),1)+"\n0\nENDSEC\n";





};



void Create(unsigned int &hnd)
{
section_handle=hnd;hnd=hnd+7;
}


};


#endif 