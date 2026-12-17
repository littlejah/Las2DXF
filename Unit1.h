//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <vcl.h>
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Dialogs.hpp>
#include <Grids.hpp>
#include <WellInfo.h>
#include <ComCtrls.hpp>
#include "dxf2000\dxf2dr14.h"
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
        TLabel *Label_FileName;
        TButton *Button_OpenFile;
        TOpenDialog *OpenDialog1;
        TStringGrid *WellDataGrid;
        TPageControl *PageControl1;
        TTabSheet *TabSheet1;
        TTabSheet *TabSheet2;
        TTabSheet *TabSheet3;
        TStringGrid *CurveGrid;
        TStringGrid *CurveDataGrid;
        TComboBox *VScale_box;
        TLabel *Label1;
        TButton *DXF_exportbutt;
        TSaveDialog *SaveDialog1;
        TButton *Button1;
        void __fastcall Button_OpenFileClick(TObject *Sender);
        void __fastcall CurveGridExit(TObject *Sender);
        void __fastcall DXF_exportbuttClick(TObject *Sender);
        void __fastcall Button1Click(TObject *Sender);

private:	// User declarations
public:		// User declarations
        __fastcall TForm1(TComponent* Owner);
         WellInfo *well;
         void ReadLASProject (AnsiString &filename);
         void FillForm ();
         double v_scale;
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
