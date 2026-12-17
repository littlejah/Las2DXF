#ifndef SECTION_HEADER_CLASS
#define SECTION_HEADER_CLASS
#include <vector.h>
#include <math.h>
#include <iostream.h>
#include <fstream>
#include <dstring.h>
#include "vertex.h"

class SECTION_HEADER
{
private:
unsigned int hand_seed;
vertex extmin;
vertex extmax;
public:
AnsiString dxf_ent;
SECTION_HEADER()
{extmin=vertex(0,0);extmax=vertex(100,100);
}
SECTION_HEADER(vertex min,vertex max)
{
extmin.x=min.x; extmin.y=min.y;
extmax.x=max.x; extmax.y=max.y;
};

void MakeSection(void)
{
dxf_ent="0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1015\n9\n$HANDSEED\n5\n"+IntToHex((int)hand_seed,1)+"\n9\n$DWGCODEPAGE\n3\nANSI_1251\n9\n$COORDS\n70\n1\n";
dxf_ent=dxf_ent+"9\n$LIMMIN\n"+"10\n"+AnsiString(extmin.x)+"\n20\n"+AnsiString(extmin.y)+"\n";
dxf_ent=dxf_ent+"9\n$LIMMAX\n"+"10\n"+AnsiString(extmax.x)+"\n20\n"+AnsiString(extmax.y)+"\n";
dxf_ent=dxf_ent+"9\n$LTSCALE\n40\n1.0\n0\nENDSEC\n";
};

void UpdateHandleSeed(unsigned int hnd)
{hand_seed=hnd+10;};

};
#endif
