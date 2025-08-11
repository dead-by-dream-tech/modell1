//---------------------------------------------------------------------------

#ifndef PCH
#define PCH

#include "NRL.h"

//---------------------------------------------------------------------------
class TPCPP		{
				public:

				TWinControl		*Owner;

				TGroupBox		*GB;
				TLabel			*LB_A;
				TLabel			*LB_L;
				TLabel			*LB_F;
				TPanel			*P_L[PP_LIT_COUNT];
				TCheckBox		*CB_F[PP_LIT_COUNT];
				TLabel			*LB_RC;

				unsigned char 	Addr;
			   //	bool			NeedUpdate;
				int				RxC;
				unsigned char 	LetPowerDn;
				unsigned char 	LetPowerUp;


				void SetLet(unsigned char ns);
				void SetFlt(unsigned char ns);
				unsigned char Let;
				__property unsigned char Flt = { write=SetFlt };

				void __fastcall OnLetClick(TObject *Sender);

				void IncRxC(void);

				void CreateControl(TWinControl *wc, int left, int top, String d);
				void DestroyControl(void);

				TPCPP(TWinControl *wc, int left, int top, unsigned char addr, String d);
				~TPCPP();
				};

//---------------------------------------------------------------------------
class TCtrlPP	{
				public:
				TWinControl	*Owner;

				TList		*ListPP;

				void CreateControl(TWinControl *wc);
				void DestroyControl(void);

				void ClearPP(void);
				void AppendPP(unsigned char addr);

				void OnPackReceived(unsigned char *rxb, int rxs);
				bool CheckUpdate(void);
				void SendUpdate(void);

				TCtrlPP(TWinControl *wc);
				~TCtrlPP();
				};

//---------------------------------------------------------------------------
class TLevel	{
				public:
				TWinControl	*Owner;
				TPanel		*P;
				TPaintBox	*PB;
				TLabel		*Text;

				unsigned char	ValueH2;
				unsigned char	ValueH3;

				void Draw(unsigned char h2, unsigned char h3);
				void __fastcall PB_OnPaint(TObject *Sender);

				void CreateControl(TWinControl *wc, int x, int y);
				void DestroyControl(void);

				TLevel(TWinControl *wc, int x, int y);
				~TLevel();
				};
//---------------------------------------------------------------------------
class TPCRL		{
				public:

				TWinControl		*Owner;

				TLevel 			*Level;

				TGroupBox		*GB;
				TLabel			*LB_D;
				TCheckBox		*CB_F;
				TLabel			*LB_RC;

				unsigned char Addr;

				void CreateControl(int x, int y, String d);
				void DestroyControl(void);

				TPCRL();
				TPCRL(TWinControl *wc, TLevel *l,int x, int y, unsigned char a, String d);
				~TPCRL();
				};

//---------------------------------------------------------------------------
class TCtrlNRL	{
				public:
				TWinControl	*Owner;

				TList		*ListRL;

				TBevel		*LB[3];
				TLabel		*LC[5];

				void CreateControl(TWinControl *wc);
				void DestroyControl(void);

				void DeleteRL(void);
				void AppendRL(unsigned char addr);

				int RxC;
				void OnPackReceived(unsigned char *rxb, int rxs);

				TCtrlNRL(TWinControl *wc);
				~TCtrlNRL();
				};

//---------------------------------------------------------------------------
class TPC		{
				public:
				TWinControl	*Owner;

				int rxc;

				TLabel 		*Label_Att;
				TLabel 		*Label_Pow;
				TComboBox	*CB_Att;
				TComboBox	*CB_Pow;


				TGroupBox	*GB_NRL;
				TCtrlNRL	*CtrlNRL;

				TGroupBox	*GB_PP;
				TCtrlPP		*CtrlPP;

				TUpDown		*UD_TH1;
				TUpDown		*UD_TH2;
				void __fastcall PC_OnThresholdCange(TObject *Sender, bool &);


				void CreateControl(TWinControl *wc, int x, int y);
				void DestroyControl(void);

				bool		NeedUpdatePP;
				bool		NeedUpdateNRL;
				bool		BusRequest;
				bool		CfgRequest;
				int			NewThreshold1;
				int			NewThreshold2;


				void OnPackReceived(unsigned char *rxb, int rxs);
				void PowerUp(void);
				void PowerDown(void);

				TPC(TWinControl *wc, int x, int y);
				~TPC();
				};
//---------------------------------------------------------------------------
#endif
