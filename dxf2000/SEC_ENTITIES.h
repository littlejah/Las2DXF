#ifndef SEC_ENTITIES_CLASS
#define SEC_ENTITIES_CLASS
#include "ENTITIES.h"
class SECTION_ENTITIES
{
ENTITIES entities;
public:
AnsiString dxf_ent;
void MakeSection(void)
{

dxf_ent="0\nSECTION\n2\nENTITIES\n";
entities.make_dxf_groups();
dxf_ent=dxf_ent+entities.dxf_ent;
dxf_ent=dxf_ent+"0\nENDSEC\n";
};

void Add(LWPOLYLINE &lwpolyline,unsigned int &hnd)
{
entities.Add(lwpolyline,hnd);
};
void Add(HATCH &hatch,unsigned int &hnd)
{
entities.Add(hatch,hnd);
};
void Add(STEXT &text,unsigned int &hnd)
{
entities.Add(text,hnd);
};
void Add(LINE &line,unsigned int &hnd)
{
entities.Add(line,hnd);
};
void Add(CIRCLE &circle,unsigned int &hnd)
{
entities.Add(circle,hnd);
};
void Add(MTEXT &mtext,unsigned int &hnd)
{
entities.Add(mtext,hnd);
};
};


#endif

 