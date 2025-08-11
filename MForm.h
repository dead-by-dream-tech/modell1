//---------------------------------------------------------------------------

#ifndef MFormH
#define MFormH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>

#include <IniFiles.hpp>
//---------------------------------------------------------------------------
#include "PP.h"
#include "NRL.h"
#include <ExtCtrls.hpp>
#include "PC.h"
#include <Buttons.hpp>
//---------------------------------------------------------------------------

#define PP_COUNT_MAX	7
#define NRL_COUNT_MAX	4

//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TGroupBox *GroupBoxNRL;
	TGroupBox *GroupBoxPP;
	TGroupBox *GB_PC;
	TGroupBox *GroupBox8;
	TComboBox *ComboBox_COMM;
	TButton *Button_UpadteCommList;
	TLabel *Label_StatusUS;
	TTimer *Timer1;
	TSpeedButton *SB_PC_On;
	TSpeedButton *SB_PC_Off;
	TGroupBox *GB_TH;
	TEdit *ED_TH1;
	TEdit *ED_TH2;
	TLabel *Label1;
	TLabel *Label2;
	TUpDown *UD_TH1;
	TUpDown *UD_TH2;
	TLabel *LB_RxCntPC;
	TButton *Button1;
	TPanel *P_H3EN;
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall Button_UpadteCommListClick(TObject *Sender);
	void __fastcall ComboBox_COMMChange(TObject *Sender);
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall SB_PC_OnClick(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall P_H3ENClick(TObject *Sender);

private:	// User declarations
public:		// User declarations

	TPP 		*PP[PP_COUNT_MAX];
	TNRL 		*NRL[NRL_COUNT_MAX];
	TIniFile	*IniFile;
	//TStrings	*IniSection;

	//TCtrlPP		*CtrlPP;
	//TCtrlNRL	*CtrlNRL;

	TPC			*PC;

	void __fastcall ProcessPack_PP_NRL(unsigned char *rxb, int s);

	__fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
