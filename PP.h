//---------------------------------------------------------------------------

#ifndef PPH
#define PPH
//---------------------------------------------------------------------------

#include <vcl.h>
#include <inifiles.hpp>

#define PP_LIT_COUNT	6


class TPP	{
			public:
			int rxc;

			TWinControl *Owner;

			TGroupBox	*GB;
			TCheckBox	*CB_Enable;
			//TCheckBox	*CB_Fault;
			TEdit		*ED_Addr;
			TUpDown		*UD_Addr;
			TGroupBox	*GB_LitOn;
			TGroupBox	*GB_LitFault;
			TCheckBox 	*CB_LitOn[PP_LIT_COUNT];
			TCheckBox 	*CB_LitFault[PP_LIT_COUNT];
			TLabel		*LB_RxCnt;

			void __fastcall OnLitFaultClick(TObject *Sender);
			void __fastcall OnAddrChange(TObject *Sender) { Addr=UD_Addr->Position;};

			unsigned char Addr;
			unsigned char LitOn;
			unsigned char Faults;

			void LoadConfigFrom(TIniFile *f, String s);
			void SaveConfigTo(TIniFile *f, String s);

			void CreateControls(TWinControl * wc);
			void DestroyControls(void);

			void OnPackReceived(unsigned char *rxb, int rxs);

			TPP(){Faults=0; LitOn=0; Addr=1; rxc=0; Owner=NULL; GB=NULL; CB_Enable=NULL; /*CB_Fault=NULL;*/ ED_Addr=NULL; UD_Addr=NULL; GB_LitOn=NULL;GB_LitFault=NULL;LB_RxCnt=NULL; for(int i=0;i<7;i++){CB_LitOn[i]=NULL; CB_LitFault[i]=NULL;} };
			TPP(TWinControl * wc) {rxc=0;  CreateControls(wc);};
			~TPP() {DestroyControls();};

			}  ;




#endif


