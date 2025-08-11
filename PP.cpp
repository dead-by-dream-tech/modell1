//---------------------------------------------------------------------------


#pragma hdrstop

#include "PP.h"
#include "serial.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void TPP :: LoadConfigFrom(TIniFile *f, String s)
{
	CB_Enable->Checked = f->ReadBool(s,TEXT("Enabled"),false);
	//CB_Fault->Checked = f->ReadBool(s,TEXT("Fault"),false);
	UD_Addr->Position = f->ReadInteger(s,TEXT("Addr"),128);
	for(int i=0;i<5;i++) CB_LitFault[i]->Checked = f->ReadBool(s,(String)TEXT("LitFault")+(String)(i+1),false);
	OnAddrChange(NULL);
	OnLitFaultClick(NULL);
}
//---------------------------------------------------------------------------
void TPP :: SaveConfigTo(TIniFile *f, String s)
{
	f->WriteBool(s,TEXT("Enabled"),CB_Enable->Checked);
	//f->WriteBool(s,TEXT("Fault"),CB_Fault->Checked);
	f->WriteInteger(s,TEXT("Addr"),ED_Addr->Text.ToInt());
	for(int i=0;i<PP_LIT_COUNT;i++) f->WriteBool(s,(String)TEXT("LitFault")+(String)(i+1),CB_LitFault[i]->Checked);

}
//---------------------------------------------------------------------------
void __fastcall TPP :: OnLitFaultClick(TObject *Sender)
{
int tag;

	if(Sender==NULL)	tag=0xFF; else tag= ((TCheckBox *)Sender)->Tag;

	if(tag&0x01){	if(CB_LitFault[0]->Checked)	Faults|=0x01;	else Faults&=0xFE;}
	if(tag&0x02){	if(CB_LitFault[1]->Checked)	Faults|=0x02;	else Faults&=0xFD;}
	if(tag&0x04){	if(CB_LitFault[2]->Checked)	Faults|=0x04;	else Faults&=0xFB;}
	if(tag&0x08){	if(CB_LitFault[3]->Checked)	Faults|=0x08;	else Faults&=0xF7;}
	if(tag&0x10){	if(CB_LitFault[4]->Checked)	Faults|=0x10;	else Faults&=0xEF;}
	if(tag&0x20){	if(CB_LitFault[5]->Checked)	Faults|=0x20;	else Faults&=0xDF;}


	//CB_Enable->Caption=(int)Faults;

}
//---------------------------------------------------------------------------
void TPP :: CreateControls(TWinControl * wc)
{
	Owner = wc;

	GB =	new TGroupBox(wc);
	GB->Left=8; GB->Top=16;	GB->Width=65; GB->Height=305;
	wc->InsertControl(GB);

	CB_Enable = new TCheckBox(GB);
	CB_Enable->Caption=TEXT("Enable");
	CB_Enable->Left=2; CB_Enable->Top=0; CB_Enable->Width=60; CB_Enable->Height=17;
	GB->InsertControl(CB_Enable);

	/*CB_Fault = new TCheckBox(GB);
	CB_Fault->Caption=TEXT("Fault");
	CB_Fault->Left=8; CB_Fault->Top=24; CB_Fault->Width=55; CB_Fault->Height=17;
	GB->InsertControl(CB_Fault);*/

	ED_Addr = new TEdit(GB);
	ED_Addr->Left=8; ED_Addr->Top=24; ED_Addr->Width=33; ED_Addr->Height=24;
	ED_Addr->Text=128;
	GB->InsertControl(ED_Addr);
	ED_Addr->OnChange=OnAddrChange;

	UD_Addr = new TUpDown (GB);
	UD_Addr->Left=41; UD_Addr->Top=24; UD_Addr->Width=19; UD_Addr->Height=24;
	UD_Addr->Max=227;	UD_Addr->Min=128; UD_Addr->Position=128;
	GB->InsertControl(UD_Addr);
	UD_Addr->Associate = ED_Addr;

	OnAddrChange(NULL);

	GB_LitOn = new TGroupBox(GB);
	GB_LitOn->Left=8; GB_LitOn->Top=48; GB_LitOn->Width=49; GB_LitOn->Height=121;
	GB_LitOn->Caption=TEXT("LitOn");
	GB->InsertControl(GB_LitOn);

	GB_LitFault = new TGroupBox(GB);
	GB_LitFault->Left=8; GB_LitFault->Top=168; GB_LitFault->Width=49; GB_LitFault->Height=121;
	GB_LitFault->Caption=TEXT("LitFault");
	GB->InsertControl(GB_LitFault);

	for(int i=0;i<PP_LIT_COUNT ;i++)
		{
		CB_LitOn[i] = new TCheckBox(GB_LitOn);
		CB_LitOn[i]->Left=8; CB_LitOn[i]->Top=16 + i*16; CB_LitOn[i]->Width=33; CB_LitOn[i]->Height=17;
		CB_LitOn[i]->Caption=i+1;
		CB_LitOn[i]->Checked=false;
		GB_LitOn->InsertControl(CB_LitOn[i]);

		CB_LitFault[i] = new TCheckBox(GB_LitFault);
		CB_LitFault[i]->Left=8; CB_LitFault[i]->Top=16 + i*16; CB_LitFault[i]->Width=33; CB_LitFault[i]->Height=17;
		CB_LitFault[i]->Caption=i+1;
		CB_LitFault[i]->Tag=1<<i;
		CB_LitFault[i]->OnClick = OnLitFaultClick;
		GB_LitFault->InsertControl(CB_LitFault[i]);
		}
	OnLitFaultClick(NULL);
	LitOn=0;

	LB_RxCnt = new TLabel(GB);
	LB_RxCnt->Left=8; LB_RxCnt->Top=286; LB_RxCnt->Width=49; LB_RxCnt->Height=16;
	LB_RxCnt->Caption=0;
	GB->InsertControl(LB_RxCnt);



}
//---------------------------------------------------------------------------
void TPP :: DestroyControls(void)
{
	if(GB==NULL) return;

	#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}
	RC(GB,LB_RxCnt);
	for(int i=0;i<PP_LIT_COUNT;i++) 	 { RC(GB_LitFault,CB_LitFault[i]); RC(GB_LitOn,CB_LitOn[i]);}
	RC(GB,GB_LitFault);
	RC(GB,GB_LitOn);
	RC(GB,UD_Addr);
	RC(GB,ED_Addr);
	//RC(GB,CB_Fault);
	RC(GB,CB_Enable);
	#undef RC(o,c)

	Owner->RemoveControl(GB);	delete GB;	GB=NULL;

}
//---------------------------------------------------------------------------
void TPP :: OnPackReceived(unsigned char *rxb, int rxs)
{
unsigned char txb[10];

//	if(rxb[0] == Addr)
		{
		if(rxb[1]==0x20 && rxs==3)
			{
			unsigned char f=LitOn^rxb[2];
			if(f&0x01) CB_LitOn[0]->Checked = rxb[2]&0x01;
			if(f&0x02) CB_LitOn[1]->Checked = rxb[2]&0x02;
			if(f&0x04) CB_LitOn[2]->Checked = rxb[2]&0x04;
			if(f&0x08) CB_LitOn[3]->Checked = rxb[2]&0x08;
			if(f&0x10) CB_LitOn[4]->Checked = rxb[2]&0x10;
			if(f&0x20) CB_LitOn[5]->Checked = rxb[2]&0x20;
			LitOn=rxb[2];

			txb[0]=rxb[0];
			txb[1]=0xA0;
			txb[2]=rxb[2]&0x3F;
			txb[3]=Faults;

			US_SendPack(txb,4);

			LB_RxCnt->Caption = (rxc++);
			}
		else if(rxb[1]==0x10 && rxs==2)
			{
			txb[0]=rxb[0];
			txb[1]=0x90;
			txb[2]=0x40;
			txb[3]=0x0;
			txb[4]=0x0;

			US_SendPack(txb,5);

			LB_RxCnt->Caption = (rxc++);
			}
		}
}
//---------------------------------------------------------------------------

