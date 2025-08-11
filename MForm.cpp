//---------------------------------------------------------------------------

#include <vcl.h>
#include <tchar.h>
#include <stdio.h>
#pragma hdrstop

#include "MForm.h"
#include "PP.h"
#include "NRL.h"

#include "serial.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	for(int i=0;i<7;i++) PP[i] = NULL;
	for(int i=0;i<4;i++) NRL[i] = NULL;
	PC=NULL;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormCreate(TObject *Sender)
{
	PC = new TPC(GB_PC,8,72);
	/*PC->CtrlNRL->LevelL ->Draw(-5,35);
	PC->CtrlNRL->LevelLC->Draw(15,25);
	PC->CtrlNRL->LevelRC->Draw(25,15);
	PC->CtrlNRL->LevelR ->Draw(40,0);*/

	IniFile=new TIniFile(ExtractFilePath( Application->ExeName ) + TEXT("voz_mod.ini"));
	IniFile->UpdateFile();
	for(int i=0;i<PP_COUNT_MAX;i++)
		{
		PP[i]= new TPP(GroupBoxPP);
		PP[i]->GB->Tag=i;
		PP[i]->GB->Left=8+(PP[i]->GB->Width+8)*i;
		PP[i]->LoadConfigFrom(IniFile, TEXT("PP") + (String) (i+1));
		}

	for(int i=0;i<NRL_COUNT_MAX;i++)
		{
		NRL[i]= new TNRL(GroupBoxNRL);
		NRL[i]->GB->Tag=i;
		NRL[i]->GB->Left=8+(NRL[i]->GB->Width+8)*i;
		NRL[i]->LoadConfigFrom(IniFile, TEXT("NRL") + (String) (i+1));
		}

	Button_UpadteCommListClick(this);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormDestroy(TObject *Sender)
{
	US_Close();

	for(int i=0; i<PP_COUNT_MAX; i++)
		{
		PP[i]->SaveConfigTo(IniFile, TEXT("PP") + (String) (i+1));
		delete PP[i];	PP[i]=NULL;
		}
	for(int i=0; i<NRL_COUNT_MAX; i++)
		{
		NRL[i]->SaveConfigTo(IniFile, TEXT("NRL") + (String) (i+1));
		delete NRL[i];	NRL[i]=NULL;
		}

	if(PC!=NULL) delete PC; PC=NULL;


	IniFile->UpdateFile();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button_UpadteCommListClick(TObject *Sender)
{
TCHAR szDevices[MAXWORD];
DWORD nsym;
int n;

	US_Close();

	ComboBox_COMM->ItemIndex=-1;
	ComboBox_COMM->Items->Clear();

	nsym = QueryDosDevice(NULL, szDevices, MAXWORD);
	n=0;
	if(nsym)
		{
		TCHAR * pszCurrentDevice  = szDevices;
		int i;
		for(i=0;i<(int)nsym;i++)
			{
			if( _tcsncmp(pszCurrentDevice,TEXT("COM"),3)==0) { ComboBox_COMM->Items->Append(pszCurrentDevice); n++;}
			pszCurrentDevice = &pszCurrentDevice[_tcslen(pszCurrentDevice)+1];
			}
		}

	if(n!=0) ComboBox_COMM->ItemIndex=0;
	ComboBox_COMMChange(NULL);

}
//---------------------------------------------------------------------------
void __fastcall TForm1::ComboBox_COMMChange(TObject *Sender)
{
	if(ComboBox_COMM->ItemIndex!=-1)
		{
		Label_StatusUS->Caption=US_Start(ComboBox_COMM->Text.c_str(), DEFAULT_BPS)?TEXT("Opened"):TEXT("Closed");
		}
}
//---------------------------------------------------------------------------
void __fastcall TForm1::ProcessPack_PP_NRL(unsigned char *rxb, int s)
{
int i;

	for(i=0;i<PP_COUNT_MAX;i++)
		if(rxb[0]==0||rxb[0]==PP[i]->Addr)
			if(PP[i]->CB_Enable->Checked)
				PP[i]->OnPackReceived(rxb,s);

	for(i=0;i<NRL_COUNT_MAX;i++)
		if(rxb[0]==0||rxb[0]==NRL[i]->Addr)
			if(NRL[i]->CB_Enable->Checked)
				NRL[i]->OnPackReceived(rxb,s);

}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
int s,j;
unsigned char rxb[10000];

	for(j=0;j<3;j++)
		if( (s=US_ReadPack(rxb, 9999)) >0 )
			{
			ProcessPack_PP_NRL(rxb,s);

			if(SB_PC_On->Down) PC->OnPackReceived(rxb,s);
			}

}
//---------------------------------------------------------------------------
void __fastcall TForm1::SB_PC_OnClick(TObject *Sender)
{

	if(SB_PC_On->Down) PC->PowerUp();
				else   PC->PowerDown();

}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{

	US_PureBuffers();

}
//---------------------------------------------------------------------------
void __fastcall TForm1::P_H3ENClick(TObject *Sender)
{
	P_H3EN->BevelOuter= P_H3EN->BevelOuter==bvLowered?bvRaised:bvLowered;
	P_H3EN->Tag=1;
}
//---------------------------------------------------------------------------





