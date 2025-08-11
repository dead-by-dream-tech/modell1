//---------------------------------------------------------------------------
#pragma hdrstop

#include <vcl.h>
#include "MForm.h"
#include "PC.h"
#include "serial.h"


//---------------------------------------------------------------------------

#pragma package(smart_init)


bool UpdatePP=false;

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TPCPP :: TPCPP(TWinControl *wc, int left, int top, unsigned char addr, String d)
{
	Addr=addr;
	//NeedUpdate=false;
	LetPowerDn=0;
	LetPowerDn=0;
	Let=0;
	RxC=0;
	CreateControl(wc,left,top,d);
}
//---------------------------------------------------------------------------
TPCPP :: ~TPCPP()
{
	DestroyControl();
}
//---------------------------------------------------------------------------
void TPCPP :: SetLet(unsigned char ns)
{
unsigned char f=ns^Let;

	if(f&0x01)	P_L[0]->BevelOuter = ns&0x01?bvLowered:bvRaised;
	if(f&0x02)	P_L[1]->BevelOuter = ns&0x02?bvLowered:bvRaised;
	if(f&0x04)	P_L[2]->BevelOuter = ns&0x04?bvLowered:bvRaised;
	if(f&0x08)	P_L[3]->BevelOuter = ns&0x08?bvLowered:bvRaised;
	if(f&0x10)	P_L[4]->BevelOuter = ns&0x10?bvLowered:bvRaised;
	if(f&0x20)	P_L[5]->BevelOuter = ns&0x20?bvLowered:bvRaised;
	Let=ns;

}
//---------------------------------------------------------------------------
void TPCPP :: SetFlt(unsigned char ns)
{
	for(int i=0;i<6;i++) {CB_F[i]->Checked= ns&0x01;	ns>>=1;	}
}
//---------------------------------------------------------------------------
void __fastcall TPCPP :: OnLetClick(TObject *Sender)
{
int tag;

	if(Sender==NULL)	tag=0xFF;
				else	{ tag= ((TPanel *)Sender)->Tag; /*NeedUpdate=true;*/ }


/*	if(tag&0x01){	if(CB_L[0]->Checked)	Let|=0x01;	else Let&=0xFE;}
	if(tag&0x02){	if(CB_L[1]->Checked)	Let|=0x02;	else Let&=0xFD;}
	if(tag&0x04){	if(CB_L[2]->Checked)	Let|=0x04;	else Let&=0xFB;}
	if(tag&0x08){	if(CB_L[3]->Checked)	Let|=0x08;	else Let&=0xF7;}
	if(tag&0x10){	if(CB_L[4]->Checked)	Let|=0x10;	else Let&=0xEF;}
	if(tag&0x20){	if(CB_L[5]->Checked)	Let|=0x20;	else Let&=0xDF;}*/


	if(tag&0x01){	if(P_L[0]->BevelOuter==bvRaised)	LetPowerUp|=0x01;	else LetPowerDn|=0x01;	}
	if(tag&0x02){	if(P_L[1]->BevelOuter==bvRaised)	LetPowerUp|=0x02;	else LetPowerDn|=0x02;	}
	if(tag&0x04){	if(P_L[2]->BevelOuter==bvRaised)	LetPowerUp|=0x04;	else LetPowerDn|=0x04;	}
	if(tag&0x08){	if(P_L[3]->BevelOuter==bvRaised)	LetPowerUp|=0x08;	else LetPowerDn|=0x08;	}
	if(tag&0x10){	if(P_L[4]->BevelOuter==bvRaised)	LetPowerUp|=0x10;	else LetPowerDn|=0x10;	}
	if(tag&0x20){	if(P_L[5]->BevelOuter==bvRaised)	LetPowerUp|=0x20;	else LetPowerDn|=0x20;	}

}
//---------------------------------------------------------------------------
void TPCPP :: IncRxC(void)
{
	LB_RC->Caption = RxC++;
}
//---------------------------------------------------------------------------
void TPCPP :: CreateControl(TWinControl *wc, int left, int top, String d)
{
	Owner = wc;

	GB =	new TGroupBox(wc);
	GB->Left=left; GB->Top=top;	GB->Width=401; GB->Height=41;
	GB->Caption = d;
	wc->InsertControl(GB);

	LB_A = new TLabel(GB);
	LB_A->Left=8; LB_A->Top=16;
	LB_A->Caption=_TEXT("Addr:")+(String)(int)Addr;
	GB->InsertControl(LB_A);

	LB_L = new TLabel(GB);
	LB_L->Left=64; LB_L->Top=16;
	LB_L->Caption=TEXT("L[6..1]");
	GB->InsertControl(LB_L);

	LB_F = new TLabel(GB);
	LB_F->Left=208; LB_F->Top=16;
	LB_F->Caption=TEXT("F[6..1]");
	GB->InsertControl(LB_F);

	for(int i=0;i<PP_LIT_COUNT ;i++)
		{
		P_L[i] = new TPanel(GB);
		P_L[i]->Caption="";
		P_L[i]->Left=104+(PP_LIT_COUNT-1-i)*16; P_L[i]->Top=16; P_L[i]->Width=17; P_L[i]->Height=17;
		P_L[i]->OnClick = OnLetClick;
		P_L[i]->Tag=1<<i;
		P_L[i]->BevelOuter=bvRaised;
		P_L[i]->BevelWidth=3;
		GB->InsertControl(P_L[i]);

		CB_F[i] = new TCheckBox(GB);
		CB_F[i]->Caption="";
		CB_F[i]->Left=248+(PP_LIT_COUNT-1-i)*16; CB_F[i]->Top=16; CB_F[i]->Width=17; CB_F[i]->Height=17;
		GB->InsertControl(CB_F[i]);
		}
	Let=0;

	LB_RC = new TLabel(GB);
	LB_RC->Left=352; LB_RC->Top=16;
	LB_RC->Caption=0;
	GB->InsertControl(LB_RC);

}
//---------------------------------------------------------------------------
void TPCPP :: DestroyControl(void)
{
	if(Owner==NULL) return;
	#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}
	RC(GB,LB_RC);
	for(int i=0;i<5;i++)	{ RC(GB,P_L[i]); RC(GB,CB_F[i]);}
	RC(GB,LB_F);
	RC(GB,LB_L);
	RC(GB,LB_A);
	RC(Owner,GB);
	#undef 	RC(o,c)
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TCtrlPP :: TCtrlPP(TWinControl *wc)
{
	ListPP = new TList;
	CreateControl(wc);
}
//---------------------------------------------------------------------------
TCtrlPP :: ~TCtrlPP()
{
	DestroyControl();
	delete ListPP;
}
//---------------------------------------------------------------------------
void TCtrlPP :: CreateControl(TWinControl *wc)
{
int wide,len, cw;

#define wide	32
#define len		(wide*3)

	if(wc==NULL) return;
	Owner=wc;

	for(int i=0;i<7;i++)
		{
		TPCPP *p;
		p=new TPCPP(wc,8,16+40*i,i,TEXT(" Dir: xz "));
		ListPP->Add(p);
		}


#undef len
#undef wide

}
//---------------------------------------------------------------------------
void TCtrlPP :: DestroyControl(void)
{
	ClearPP();
}
//---------------------------------------------------------------------------
void TCtrlPP :: ClearPP(void)
{
	while(ListPP->Count>0){	if(ListPP->Last()!=NULL) delete (TPCPP*) ListPP->Last(); ListPP->Remove(ListPP->Last());}
}
//---------------------------------------------------------------------------
void TCtrlPP :: AppendPP(unsigned char addr)
{
int i;
TPCPP *p;
		p=new TPCPP(Owner,8,16+40*(ListPP->Count),addr,TEXT(" Dir: xz "));
		ListPP->Add(p);

		switch(ListPP->Count)
			{
			case 1:	((TPCPP *)ListPP->Items[0])->GB->Caption=TEXT(" Dir: F. ");
					break;

			case 2:	((TPCPP *)ListPP->Items[0])->GB->Caption=TEXT(" Dir: F.R. ");
					((TPCPP *)ListPP->Items[1])->GB->Caption=TEXT(" Dir: F.L. ");
					break;

			case 3:	((TPCPP *)ListPP->Items[0])->GB->Caption=TEXT(" Dir: F.R. ");
					((TPCPP *)ListPP->Items[1])->GB->Caption=TEXT(" Dir: F.L. ");
					((TPCPP *)ListPP->Items[2])->GB->Caption=TEXT(" Dir: B. ");
					break;

			case 4:	((TPCPP *)ListPP->Items[0])->GB->Caption=TEXT(" Dir: F.R. ");
					((TPCPP *)ListPP->Items[1])->GB->Caption=TEXT(" Dir: F. ");
					((TPCPP *)ListPP->Items[2])->GB->Caption=TEXT(" Dir: F.L. ");
					((TPCPP *)ListPP->Items[3])->GB->Caption=TEXT(" Dir: B. ");
					break;

			case 5:	((TPCPP *)ListPP->Items[0])->GB->Caption=TEXT(" Dir: F.R. ");
					((TPCPP *)ListPP->Items[1])->GB->Caption=TEXT(" Dir: F.L. ");
					((TPCPP *)ListPP->Items[2])->GB->Caption=TEXT(" Dir: L. ");
					((TPCPP *)ListPP->Items[3])->GB->Caption=TEXT(" Dir: B. ");
					((TPCPP *)ListPP->Items[4])->GB->Caption=TEXT(" Dir: R. ");
					break;

			case 7:	((TPCPP *)ListPP->Items[0])->GB->Caption=TEXT(" Dir: F.R. ");
					((TPCPP *)ListPP->Items[1])->GB->Caption=TEXT(" Dir: F.C.R. ");
					((TPCPP *)ListPP->Items[2])->GB->Caption=TEXT(" Dir: F.C.L. ");
					((TPCPP *)ListPP->Items[3])->GB->Caption=TEXT(" Dir: F.L. ");
					((TPCPP *)ListPP->Items[4])->GB->Caption=TEXT(" Dir: L. ");
					((TPCPP *)ListPP->Items[5])->GB->Caption=TEXT(" Dir: B. ");
					((TPCPP *)ListPP->Items[6])->GB->Caption=TEXT(" Dir: R. ");
					break;

			default:for(i=0;i<ListPP->Count;i++) ((TPCPP *)ListPP->Items[i])->GB->Caption=TEXT(" Dir: xz! ");
					break;
			}
}
//---------------------------------------------------------------------------
void TCtrlPP :: OnPackReceived(unsigned char *rxb, int rxs)
{
int i;
TPCPP *p;

	if(ListPP==NULL)	return;
	if(ListPP->Count<1)	return;


	for(i=0;i<ListPP->Count;i++)
		{
		if(((TPCPP*)ListPP->Items[i])->Addr==rxb[0])
			if(rxb[1]==0xA0)
				{
				((TPCPP*)ListPP->Items[i])->SetLet(rxb[2]);
				((TPCPP*)ListPP->Items[i])->Flt=rxb[3];
				((TPCPP*)ListPP->Items[i])->IncRxC();
				}
		}
}
//---------------------------------------------------------------------------
bool TCtrlPP :: CheckUpdate(void)
{
unsigned char r; r=0; for(int i=0; i<ListPP->Count; i++) r|=(((TPCPP*)ListPP->Items[i])->LetPowerDn|((TPCPP*)ListPP->Items[i])->LetPowerUp);	return r?true:false;
}
//---------------------------------------------------------------------------
void TCtrlPP :: SendUpdate(void)
{
int i,s;
TPCPP *p;
unsigned long to;
unsigned char buf[1024];


	for(i=0; i<ListPP->Count; i++)
		{
		p=(TPCPP*)ListPP->Items[i];
		if( p->LetPowerDn || p->LetPowerUp  )
			{
			buf[0]= p->Addr;
			buf[1]= 0x20;
			buf[2]= (p->Let | p->LetPowerUp) & ~p->LetPowerDn;
			UpdatePP=true;
			US_SendPack(buf,3);

			to = GetTickCount()+200;
			while( GetTickCount()<to )
				{
				if( (s=US_ReadPack(buf,1000))>0 )
					{
					Form1->ProcessPack_PP_NRL(buf,s);

					if(s==4 && buf[0]==p->Addr && buf[1]==0xA0)
						{ p->LetPowerDn=0; p->LetPowerUp=0; break;}
					}
				}
			UpdatePP=false;
			}
		}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TLevel :: TLevel(TWinControl *wc, int x, int y)
{
	Owner=wc; P=NULL; PB=NULL; Text=NULL; ValueH2=0x80; ValueH3=0x80;
	CreateControl(wc,x,y);
}
//---------------------------------------------------------------------------
TLevel :: ~TLevel()
{
	DestroyControl();
}
//---------------------------------------------------------------------------
void TLevel :: CreateControl(TWinControl *wc, int x, int y)
{
	if(wc==NULL) return;

	P = new TPanel(wc);
	P->Top=y;
	P->Left=x;
	P->Height=225;
	P->Width=25;
	P->BevelInner = bvLowered;
	P->BevelOuter = bvLowered;
	P->Color = clBlack;
	wc->InsertControl(P);

	PB = new TPaintBox(P);
	PB->Align = alClient;
	PB->Color = clBlack;
	P->InsertControl(PB);
	PB->OnPaint = PB_OnPaint;

	Text = new TLabel(wc);
	Text->Alignment = taRightJustify;
	Text->AutoSize = false;
	Text->Top = y+230;
	Text->Left = x;
	Text->Width = 25;
	Text->Height = 19;
	Text->Font->Height=-16;
	Text->Font->Name="Tahoma";
	Text->Font->Style = TFontStyles() << fsBold ;
	Text->Caption ="00";
	wc->InsertControl(Text);
}
//---------------------------------------------------------------------------
void TLevel :: DestroyControl(void)
{
	if(Owner==NULL) return;
	#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}
	RC(Owner,Text);
	RC(P,PB);
	RC(Owner,P);
	#undef 	RC(o,c)
}
//---------------------------------------------------------------------------
void TLevel :: Draw(unsigned char h2, unsigned char h3)
{
int i,nint,ost,h,ch;
TColor col[2]={clLime, clRed};
int bw= PB->ClientWidth;
float fn,fost;
TRect rect;
unsigned char val, in[2];

	ValueH2=h2; ValueH3=h3;

	in[0]=h2;
	in[1]=h3;
	if(*(signed char*)&h2>*(signed char*)&h3) 	{Text->Caption=(int)*(signed char*)&h2;}
										else	{Text->Caption=(int)*(signed char*)&h3;}


	rect.Left=2; rect.Right=bw-2; rect.Top=0; rect.Bottom=PB->ClientHeight-2;
	PB->Canvas->Brush->Color=clBlack;
	PB->Canvas->Brush->Style=bsSolid;
	PB->Canvas->FillRect(rect);


	for(int n=0; n<2; n++)
		{
		val=in[n];

		if(val>127) val=0;
		if(val>40) val=40;

		nint	= ((int)val*2)/5;
		ost 	= ((int)val*2)%5;

		PB->Canvas->Brush->Color=col[n];
		PB->Canvas->Brush->Style=bsSolid;

		h=(PB->ClientHeight-4-(6*3))/16-2;
		ch=PB->ClientHeight;

		if(n==0){ rect.Left=  2;			rect.Right= bw/2-1;	}
		else 	{ rect.Left=  bw/2+1;		rect.Right= bw-2;	}


		for(i=0;i<nint;i++)
			{
			rect.Bottom= ch-2 - ((ch-(6*3+4))*i)/16 - ((i>>2)&3)*6;
			rect.Top=rect.Bottom - h;

			PB->Canvas->FillRect(rect);
			}

		rect.Bottom= ch-2 - ((ch-(6*3+4))*i+1)/16 - ((i>>2)&3)*6;
		rect.Top=rect.Bottom - (h*ost)/5;
		PB->Canvas->FillRect(rect);
		}
}
//---------------------------------------------------------------------------
void __fastcall TLevel :: PB_OnPaint(TObject *Sender)
{
	Draw(ValueH2,ValueH3);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TPCRL :: TPCRL()
{
	Owner=NULL; Level=NULL; GB=NULL; LB_D=NULL; CB_F=NULL; LB_RC=NULL;
}
//---------------------------------------------------------------------------
TPCRL :: TPCRL(TWinControl *wc, TLevel *l,int x, int y, unsigned char a, String d)
{
	Owner=wc;
	Level=l;
	Addr=a;
	CreateControl(x,y,d);
 }
//---------------------------------------------------------------------------
TPCRL :: ~TPCRL()
{
	DestroyControl();
}
//---------------------------------------------------------------------------
void TPCRL :: CreateControl(int x, int y, String d)
{
	if(Owner==NULL) return;

	GB = new TGroupBox(Owner);
	GB->Left = x;
	GB->Top=y;
	GB->Width=183;
	GB->Height=41;
	GB->Caption= TEXT(" Addr: ")+(String)(int)Addr +TEXT(" ");
	Owner->InsertControl(GB);

	LB_D = new TLabel(GB);
	LB_D->Left=8;
	LB_D->Top=16;
	LB_D->Caption=TEXT("Dir: ") + d;
	GB->InsertControl(LB_D);

	CB_F = new TCheckBox(GB);
	CB_F->Left=72;
	CB_F->Top=16;
	CB_F->Width=55;
	CB_F->Caption=TEXT("Fault");
	GB->InsertControl(CB_F);

	LB_RC = new TLabel(GB);
	LB_RC->Left=135;
	LB_RC->Top=16;
	LB_RC->Caption=12345;
	GB->InsertControl(LB_RC);
}
//---------------------------------------------------------------------------
void TPCRL :: DestroyControl(void)
{
	if(Owner==NULL) return;
	#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}
	RC(GB,LB_RC);
	RC(GB,CB_F);
	RC(GB,LB_D);
	RC(Owner,GB);
	#undef 	RC(o,c)
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TCtrlNRL :: TCtrlNRL(TWinControl *wc)
{
int i;
	Owner=wc;
	ListRL=NULL;
	RxC=0;
	for(i=0;i<3;i++) { LB[i]=NULL; LC[i]=NULL; } LC[3]=NULL; LC[4]=NULL;
	ListRL 	= new TList;
	CreateControl(wc);
}
//---------------------------------------------------------------------------
TCtrlNRL :: ~TCtrlNRL()
{
	DestroyControl();
	delete ListRL;
}
//---------------------------------------------------------------------------
void TCtrlNRL :: CreateControl(TWinControl *wc)
{
int wide,len, cw, i;

//#define wide	32
//#define len		(wide*3)

	if(wc==NULL) return;
	Owner=wc;

	for(i=0;i<3;i++)
		{
		LB[i] = new TBevel(wc);
		LB[i]->Left = 280;
		LB[i]->Top = 73 + 56*i;
		LB[i]->Width = 121;
		LB[i]->Height=3;
		wc->InsertControl(LB[i]);
		}

	for(i=0;i<5;i++)
		{
		LC[i] = new TLabel(wc);
		LC[i]->Caption = (i*10);
		LC[i]->Left = 384;
		LC[i]->Top  = 242+1 - i*56;
		wc->InsertControl(LC[i]);
		}
	LC[0]->Caption = "2.5";
	LC[0]->Top = 225;

	for(int i=0;i<4;i++)
		{
		ListRL->Add(new TPCRL(wc,new TLevel(wc,264 + 32*(3-i),16),8,104+40*i,i,TEXT("xz")));
		}

//#undef len
//#undef wide

}
//---------------------------------------------------------------------------
void TCtrlNRL :: DestroyControl(void)
{
int i;

	if(Owner!=NULL)
		{
		#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}
		for(i=0;i<3;i++) RC(Owner,LB[i]);
		for(i=0;i<5;i++) RC(Owner,LC[i]);
		#undef 	RC
		}

	DeleteRL();

}
//---------------------------------------------------------------------------
void TCtrlNRL :: DeleteRL(void)
{
TPCRL * p;
	while(ListRL->Count>0)
		{
		if((p=(TPCRL*)ListRL->Last())!=NULL) { if( p->Level!=NULL ) delete p->Level;	delete p; }
		ListRL->Remove(ListRL->Last());
		}
}
//---------------------------------------------------------------------------
void TCtrlNRL :: AppendRL(unsigned char addr)
{
TPCRL *p;

		p=new TPCRL(Owner,new TLevel(Owner,264 + 32*(3-ListRL->Count),16),8,104+40*(ListRL->Count),addr,TEXT("xz"));
		ListRL->Add(p);

		switch(ListRL->Count)
			{
			case 1:	((TPCRL *)ListRL->Items[0])->LB_D->Caption=TEXT("Dir: F.");
					break;

			case 2:	((TPCRL *)ListRL->Items[0])->LB_D->Caption=TEXT("Dir: F.R.");
					((TPCRL *)ListRL->Items[1])->LB_D->Caption=TEXT("Dir: F.L.");
					break;

			case 3:	((TPCRL *)ListRL->Items[0])->LB_D->Caption=TEXT("Dir: F.R.");
					((TPCRL *)ListRL->Items[1])->LB_D->Caption=TEXT("Dir: F.C.");
					((TPCRL *)ListRL->Items[2])->LB_D->Caption=TEXT("Dir: F.L.");
					break;

			case 4:	((TPCRL *)ListRL->Items[0])->LB_D->Caption=TEXT("Dir: F.R.");
					((TPCRL *)ListRL->Items[1])->LB_D->Caption=TEXT("Dir: F.C.R.");
					((TPCRL *)ListRL->Items[2])->LB_D->Caption=TEXT("Dir: F.C.L.");
					((TPCRL *)ListRL->Items[3])->LB_D->Caption=TEXT("Dir: F.L.");
					break;

			default:((TPCRL *)ListRL->Items[0])->LB_D->Caption=TEXT("Dir: xz!");
					((TPCRL *)ListRL->Items[1])->LB_D->Caption=TEXT("Dir: xz!");
					((TPCRL *)ListRL->Items[2])->LB_D->Caption=TEXT("Dir: xz!");
					((TPCRL *)ListRL->Items[3])->LB_D->Caption=TEXT("Dir: xz!");
					break;
			}
}
//---------------------------------------------------------------------------
void TCtrlNRL :: OnPackReceived(unsigned char *rxb, int rxs)
{
int i;
signed short h2,h3;
TPCRL *p;

	if(ListRL==NULL)	return;
	if(ListRL->Count<1)	return;

	for(i=0;i<ListRL->Count;i++)
		{
		p=(TPCRL*)ListRL->Items[i];
		if(p->Addr==rxb[0])
			if(rxb[1]==0x8A)
				{
				memcpy(&h2,&rxb[2],2);
				memcpy(&h3,&rxb[4],2);
				p->Level->Draw(h2,h3);
				p->LB_RC->Caption = RxC++;
				}

		}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
TPC :: TPC(TWinControl *wc, int x, int y)
{
int i;
	rxc=0;
	Owner = wc;
	GB_NRL = NULL;	CtrlNRL=NULL; GB_PP=NULL; CtrlPP=NULL;
	Label_Att = NULL; Label_Pow=NULL; CB_Att=NULL; CB_Pow=NULL;
	UD_TH1=NULL; UD_TH2=NULL;	//ED_TH1=NULL; ED_TH2=NULL;
	NewThreshold1=0; NewThreshold2=0;
	NeedUpdatePP=false; NeedUpdateNRL=false; BusRequest=false; CfgRequest=false;


	CreateControl(wc,x,y);

}
//---------------------------------------------------------------------------
TPC :: ~TPC()
{
	DestroyControl();
}
//---------------------------------------------------------------------------
void TPC :: CreateControl(TWinControl *wc, int x, int y)
{
int i;
String satt[7]={TEXT("0"),TEXT("10"),TEXT("20"),TEXT("30"),TEXT("40"),TEXT("50"),NULL};
String spow[10]={TEXT("off"),TEXT("1"),TEXT("2"),TEXT("3"),TEXT("4"),TEXT("5"),TEXT("6"),TEXT("7"),TEXT("8"),NULL};

	if(wc==NULL) return;
	Owner = wc;

	UD_TH1 = Form1->UD_TH1;
	UD_TH1->OnChanging=PC_OnThresholdCange;
	UD_TH2 = Form1->UD_TH2;
	UD_TH2->OnChanging=PC_OnThresholdCange;


	GB_NRL = new TGroupBox(wc);
	GB_NRL->Left = x;
	GB_NRL->Top = y;
	GB_NRL->Width=417;
	GB_NRL->Height=273;
	GB_NRL->Caption = " NRL ";
	wc->InsertControl(GB_NRL);

	Label_Att = new TLabel(GB_NRL);
	Label_Att->Top	= 24;
	Label_Att->Left 	= 8;
	Label_Att->Caption="Att";
	GB_NRL->InsertControl(Label_Att);


	Label_Pow = new TLabel(GB_NRL);
	Label_Pow->Top	= 24;
	Label_Pow->Left 	= 104;
	Label_Pow->Caption="Pow";
	GB_NRL->InsertControl(Label_Pow);

	CB_Att = new TComboBox(GB_NRL);
	CB_Att->Top		= 24;
	CB_Att->Left 	= 40;
	CB_Att->Width	= 49;
	GB_NRL->InsertControl(CB_Att);
	for(i=0;i<6;i++) CB_Att->Items->Append(satt[i]);
	CB_Att->ItemIndex=0;

	CB_Pow = new TComboBox(GB_NRL);
	CB_Pow->Top		= 24;
	CB_Pow->Left 	= 136;
	CB_Pow->Width	= 49;
	GB_NRL->InsertControl(CB_Pow);
	for(i=0;i<9;i++) CB_Pow->Items->Append(spow[i]);
	CB_Pow->ItemIndex=8;


	CtrlNRL = new TCtrlNRL(GB_NRL);

	GB_PP = new TGroupBox(wc);
	GB_PP->Left = x;
	GB_PP->Top = y + 272;
	GB_PP->Width=417;
	GB_PP->Height=304;
	GB_PP->Caption = " PP ";
	wc->InsertControl(GB_PP);

	CtrlPP = new TCtrlPP(GB_PP);

}
//---------------------------------------------------------------------------
void TPC :: DestroyControl(void)
{

	#define RC(o,c)	if((c)!=NULL) {(o)->RemoveControl(c); delete (c); (c)=NULL;}



	if(CtrlPP !=NULL) delete CtrlPP;  CtrlPP =NULL;
	if(CtrlNRL!=NULL) delete CtrlNRL; CtrlNRL=NULL;

	if(GB_NRL!=NULL)
		{
		RC(GB_NRL,CB_Pow);
		RC(GB_NRL,CB_Att);
		RC(GB_NRL,Label_Pow);
		RC(GB_NRL,Label_Att);
		}


	if(Owner!=NULL)
		{
		RC(Owner,GB_PP);
		RC(Owner,GB_NRL);
		}

	#undef RC(o,c)

	UD_TH1=NULL;
	UD_TH2=NULL;

}
//---------------------------------------------------------------------------
void __fastcall TPC :: PC_OnThresholdCange(TObject *Sender,bool &b)
{
	if		(Sender==Form1->UD_TH1)	NewThreshold1=UD_TH1->Position;
	else if	(Sender==Form1->UD_TH2)	NewThreshold2=UD_TH2->Position;
}
//---------------------------------------------------------------------------
void TPC :: OnPackReceived(unsigned char *rxb, int rxs)
{
int i;
unsigned char txb[10];

	if((int)rxb[0] == 0x31)    // if addr = PC
		{
		if((rxb[1]==0x30 && rxs==5) || (rxb[1]==0x32 && rxs==20) )
			{
		   //	if(rxb[3]) UD_TH1->Position=rxb[3];
		   //	if(rxb[4]) UD_TH2->Position=rxb[4];

			if( rxb[2]&0x01 ) // bus granted
				{
				// exchange ...
				CtrlPP->SendUpdate();
				//	CtrlNRL->SendUpdate();

				BusRequest=false;
				}
			else if(!BusRequest)
				{
				BusRequest = CtrlPP->CheckUpdate();// | CtrlNRL->CheckUpdate();
				}

			if(!Form1->P_H3EN->Tag) Form1->P_H3EN->BevelOuter= (rxb[2]&0x04)?bvLowered:bvRaised;


			if(rxb[1]==0x32)
				{
				CtrlNRL->DeleteRL();
				for(i=0;i<8;i++)
					if(rxb[5+i]!=0)
						CtrlNRL->AppendRL(rxb[5+i]);
				NeedUpdateNRL=false;

				CtrlPP->ClearPP();
				for(i=0;i<7;i++)
					if(rxb[13+i]!=0)
						CtrlPP->AppendPP(rxb[13+i]);
				NeedUpdatePP=false;

				CfgRequest=false;
				}


			txb[0]=rxb[0];
			txb[1]=0xB0;
			txb[2]=0;
			if(BusRequest)   txb[2]|=0x01;
			if(CfgRequest)   txb[2]|=0x02;
			//if(Form1->P_H3EN->Tag)
			  //	{
				if(Form1->P_H3EN->BevelOuter==bvLowered) txb[2]|=0x04; Form1->P_H3EN->Tag=0;
				//}
//			   else  txb[2]|=rxb[2]&0x04;


			txb[3]=NewThreshold1;   NewThreshold1=0;
			txb[4]=NewThreshold2;	NewThreshold2=0;

			US_SendPack(txb,5);

			Form1->LB_RxCntPC->Caption = (rxc++);
			}
	  //	else if(rxb[1]==0x10 && rxs==2)

		}
	  else  // if addr != PC
		{
		if(CtrlPP!=NULL)	CtrlPP->OnPackReceived(rxb,rxs);
		if(CtrlNRL!=NULL)	CtrlNRL->OnPackReceived(rxb,rxs);
		}

}
//---------------------------------------------------------------------------
void TPC :: PowerUp(void)
{

	CfgRequest=true;
	NeedUpdateNRL=false;
	NeedUpdatePP=false;

}
//---------------------------------------------------------------------------
void TPC :: PowerDown(void)
{


}
//---------------------------------------------------------------------------

