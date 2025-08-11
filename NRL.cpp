//---------------------------------------------------------------------------


#pragma hdrstop

#include "NRL.h"
#include "serial.h"


const STimeDiagram td300 = {2,{0,0,0},4000,0,2000,2000,3800,3950,3900,3940,3700,3945};


//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TNRL::TNRL()
{
	Addr=1; H2=0; H3=0; PowerOn=0; rxc=0; Owner=NULL; GB=NULL; CB_Enable=NULL; CB_Fault=NULL; ED_Addr=NULL; UD_Addr=NULL; TB_H2=NULL;TB_H3=NULL;LB_H2=NULL;LB_H3=NULL;LB_Max=NULL;LB_Min=NULL;LB_RxCnt=NULL; Params.TxPower=4;Params.RxAtt=1;Params.Mode=1;Params.WindowSize=4;Params.Volume=16;Params.FlagUseFFT=0;Params.SoundSource3H=0;Params.FlagSleep=0;
	memcpy(&td,&td300,sizeof(STimeDiagram));
	memset(&te,0,sizeof(STimeExecution));
}
//---------------------------------------------------------------------------
TNRL::TNRL(TWinControl * wc)
{
	PowerOn=0; rxc=0;  Params.TxPower=4;Params.RxAtt=1;Params.Mode=1;Params.WindowSize=4;Params.Volume=16;Params.FlagUseFFT=0;Params.SoundSource3H=0;Params.FlagSleep=0;
	memcpy(&td,&td300,sizeof(STimeDiagram));
	memset(&te,0,sizeof(STimeExecution));
	CreateControls(wc);
}
//---------------------------------------------------------------------------
TNRL::~TNRL()
{
	DestroyControls();
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void __fastcall  TNRL::OnTrackBarChange(TObject *Sender)
{
	if(TB_H2==Sender) { H2=(signed short)(40-TB_H2->Position);	LB_H2->Caption=TEXT("2:")+(String)H2; }
	if(TB_H3==Sender) { H3=(signed short)(40-TB_H3->Position);	LB_H3->Caption=TEXT("3:")+(String)H3; }
}
//---------------------------------------------------------------------------
void TNRL :: LoadConfigFrom(TIniFile *f, String s)
{
	CB_Enable->Checked = f->ReadBool(s,TEXT("Enabled"),false);
	CB_Fault->Checked = f->ReadBool(s,TEXT("Fault"),false);
	UD_Addr->Position = f->ReadInteger(s,TEXT("Addr"),128);
	TB_H2->Position = f->ReadInteger(s,(String)TEXT("LevelH2"),40);
	TB_H3->Position = f->ReadInteger(s,(String)TEXT("LevelH3"),40);

	OnTrackBarChange(TB_H2);
	OnTrackBarChange(TB_H3);
	OnAddrChange(NULL);
}
//---------------------------------------------------------------------------
void TNRL :: SaveConfigTo(TIniFile *f, String s)
{
	f->WriteBool(s,TEXT("Enabled"),CB_Enable->Checked);
	f->WriteBool(s,TEXT("Fault"),CB_Fault->Checked);
	f->WriteInteger(s,TEXT("Addr"),ED_Addr->Text.ToInt());
	f->WriteInteger(s,TEXT("LevelH2"),TB_H2->Position);
	f->WriteInteger(s,TEXT("LevelH3"),TB_H3->Position);
}
//---------------------------------------------------------------------------
void TNRL :: CreateControls(TWinControl * wc)
{

	Owner = wc;

	GB =	new TGroupBox(wc);
	GB->Left=8; GB->Top=16;	GB->Width=73; GB->Height=305;
	GB->ShowHint=true;
	wc->InsertControl(GB);

	CB_Enable = new TCheckBox(GB);
	CB_Enable->Caption=TEXT("Enable");
	CB_Enable->Left=8; CB_Enable->Top=0; CB_Enable->Width=60; CB_Enable->Height=17;
	GB->InsertControl(CB_Enable);

	CB_Fault = new TCheckBox(GB);
	CB_Fault->Caption=TEXT("Fault");
	CB_Fault->Left=8; CB_Fault->Top=24; CB_Fault->Width=49; CB_Fault->Height=17;
	CB_Fault->Enabled=false;
	GB->InsertControl(CB_Fault);

	ED_Addr = new TEdit(GB);
	ED_Addr->Left=8; ED_Addr->Top=48; ED_Addr->Width=41; ED_Addr->Height=24;
	ED_Addr->Text=128;
	ED_Addr->OnChange=OnAddrChange;
	GB->InsertControl(ED_Addr);

	UD_Addr = new TUpDown (GB);
	UD_Addr->Left=49; UD_Addr->Top=48; UD_Addr->Width=19; UD_Addr->Height=24;
	UD_Addr->Max=227;	UD_Addr->Min=1; UD_Addr->Position=1;
	GB->InsertControl(UD_Addr);
	UD_Addr->Associate = ED_Addr;

	LB_H2 = new TLabel(GB);
	LB_H2->Left=4; LB_H2->Top=75; LB_H2->Width=15; LB_H2->Height=16;
	LB_H2->Caption=TEXT("H2:");
	GB->InsertControl(LB_H2);

	LB_H3= new TLabel(GB);
	LB_H3->Left=36; LB_H3->Top=75; LB_H3->Width=15; LB_H3->Height=16;
	LB_H3->Caption=TEXT("H3:");
	GB->InsertControl(LB_H3);

	LB_Max= new TLabel(GB);
	LB_Max->Left=56; LB_Max->Top=88; LB_Max->Width=14; LB_Max->Height=16;
	LB_Max->Caption=45;
	GB->InsertControl(LB_Max);

	LB_Min= new TLabel(GB);
	LB_Min->Left=56; LB_Min->Top=265; LB_Min->Width=12; LB_Min->Height=16;
	LB_Min->Caption=-5;
	GB->InsertControl(LB_Min);

	LB_RxCnt = new TLabel(GB);
	LB_RxCnt->Left=8; LB_RxCnt->Top=280; LB_RxCnt->Width=49; LB_RxCnt->Height=16;
	LB_RxCnt->Caption=0;
	GB->InsertControl(LB_RxCnt);

	TB_H2 = new TTrackBar (GB);
	TB_H2->Orientation=trVertical;
	TB_H2->Left=8; TB_H2->Top=88; TB_H2->Width=25; TB_H2->Height=194;
	TB_H2->Max=45; TB_H2->Min=-5; TB_H2->Position=40;
	GB->InsertControl(TB_H2);
	TB_H2->OnChange = OnTrackBarChange;

	TB_H3 = new TTrackBar (GB);
	TB_H3->Orientation=trVertical;
	TB_H3->Left=32; TB_H3->Top=88; TB_H3->Width=25; TB_H3->Height=194;
	TB_H3->Max=45; TB_H3->Min=-5; TB_H3->Position=40;
	TB_H3->OnChange = OnTrackBarChange;
	GB->InsertControl(TB_H3);

	OnTrackBarChange(TB_H2);
	OnTrackBarChange(TB_H3);
	OnAddrChange(NULL);

	UpdateHint();

}
//---------------------------------------------------------------------------
void TNRL :: DestroyControls(void)
{
	if(GB==NULL) return;

	#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}
	RC(GB,TB_H3);
	RC(GB,TB_H2);
	RC(GB,LB_RxCnt);
	RC(GB,LB_Min);
	RC(GB,LB_Max);
	RC(GB,LB_H3);
	RC(GB,LB_H2);
	RC(GB,UD_Addr);
	RC(GB,ED_Addr);
	RC(GB,CB_Fault);
	RC(GB,CB_Enable);
	#undef RC(o,c)

	Owner->RemoveControl(GB);	delete GB;	GB=NULL;

}
//---------------------------------------------------------------------------
void TNRL :: UpdateHint(void)
{
String h;

	h = PowerOn?TEXT("Power: ON\r\n"):TEXT("Power: OFF\r\n");
	h+= TEXT("TxP: ") + (String)(int)Params.TxPower + TEXT("\r\n");
	h+= TEXT("ATT: ") + (String)(int)Params.RxAtt + TEXT("\r\n");
	h+= TEXT("Mode: ") + (String)(int)Params.Mode + TEXT("\r\n");
	h+= TEXT("WSize: ") + (String)((int)1<<Params.WindowSize) + TEXT("\r\n");
	h+= TEXT("Vol: ") + (String)(int)Params.Volume + TEXT("\r\n");
	h+= TEXT("FFT: ") + (String)(Params.FlagUseFFT?TEXT("YES"):TEXT("NO")) + TEXT("\r\n");
	h+= TEXT("SSrc: ") + (String)(Params.SoundSource3H?TEXT("H2"):TEXT("H3")) + TEXT("\r\n");
	h+= TEXT("Sleep: ") + (String)(Params.FlagSleep?TEXT("YES"):TEXT("NO")) + TEXT("\r\n");
	h+= TEXT("\r\n");
	h+= TEXT("Tp: ")+ (String)(int)td.Tp  + TEXT("\r\n");
	h+= TEXT("tdst: ")+ (String)(int)td.tdst  + TEXT("\r\n");
	GB->Hint=h;

}
//---------------------------------------------------------------------------
void TNRL :: OnPackReceived(unsigned char *rxb, int rxs)
{
unsigned char txb[1090];
bool r=false,u=false;

	//if((int)rxb[0] == Addr)
		{
		switch(rxb[1])
			{
			case 0x0A:	// request data, from pult
						txb[0] = rxb[0];
						txb[1] = 0x8A;
						txb[2] = ((unsigned char *)&H2)[0];
						txb[3] = ((unsigned char *)&H2)[1];
						txb[4] = ((unsigned char *)&H3)[0];
						txb[5] = ((unsigned char *)&H3)[1];
						txb[6] = 70; // Vbat

						US_SendPack(txb,7);
						r=true;
					break;

			case 0x08:	// pult set SParams
						Params.TxPower 			= rxb[2];
						Params.RxAtt 			= rxb[3];
						Params.Mode		 		= rxb[4];
						Params.WindowSize		= (uint16_t)rxb[5];
						Params.Volume 			= (uint16_t)rxb[6];
						Params.SoundSource3H 	= rxb[7];
						Params.FlagUseFFT		= rxs>8?rxb[8]:0;
						Params.FlagSleep		= 0;

						// answer
						txb[0] = rxb[0];
						txb[1] = 0x88;
						US_SendPack(txb,2);
						r=true; u=true;
						break;

			case 0x06:	// main power control, from pult
						if	   (rxb[2]==0xFF)	{ PowerOn=0;}
						else if(rxb[2]==0x00)	{ PowerOn=0;}
						else				 	{ PowerOn=1;}
						txb[0] = rxb[0];
						txb[1] = 0x86;
						txb[2] = PowerOn;
						US_SendPack(txb,3);
						r=true; u=true;
						break;

			case 0x07:	// request SParams? from pult
						txb[0] = rxb[0];
						txb[1] = 0x87;
						txb[2] = 8;//DEFAULT_POWER300;
						txb[3] = 8;//DEFAULT_POWER20K;
						if(Params.FlagSleep)
							{
							txb[4] = Params.FlagSleep;
							txb[5] = Params.Mode;
							txb[6] = Params.TxPower;
							txb[7] = Params.RxAtt;
							txb[8] = Params.SoundSource3H;
							}
						   else
							{
							txb[4] = Params.FlagSleep;
							txb[5] = 1;// listen
							txb[6] = 0;// listen
							txb[7] = 0;//DEFAULT_RXATT;
							txb[8] = 0;//DEFAULT_SOUNDSOURCE3H;
							}
						txb[9]  = (unsigned char)Params.WindowSize;
						txb[10] = (unsigned char)Params.Volume;
						txb[11] = (unsigned char)Params.FlagUseFFT;
						US_SendPack(txb,12);
						r=true;
						break;


			case 0x10:	// Get version
						txb[0]=rxb[0];
						txb[1]=0x90;
						txb[2]=0x05;
						txb[3]=0x04;
						txb[4]=0x0;

						US_SendPack(txb,5);
						r=true;
						break;

			case 0x13:	//Get Ttming diagram
						txb[0]=rxb[0];
						txb[1]=0x93;
						memcpy(&txb[2],&td,sizeof(STimeDiagram));
						memset(&txb[2+sizeof(STimeDiagram)],0,sizeof(STimeExecution));

						US_SendPack(txb,2+sizeof(STimeDiagram)+sizeof(STimeExecution));
						r=true;
						break;

			case 0x14:	//Set Ttming diagram
						memcpy(&td,&rxb[2],sizeof(STimeDiagram));
						txb[0]=rxb[0];
						txb[1]=0x94;
						US_SendPack(txb,2);
						r=true;
						break;

			}
		if(r) LB_RxCnt->Caption=(rxc++);
		if(u) UpdateHint();

		}


}
//---------------------------------------------------------------------------

