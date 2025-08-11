//---------------------------------------------------------------------------
#ifndef NRLH
#define NRLH

//---------------------------------------------------------------------------
#include <vcl.h>
#include <inifiles.hpp>

//---------------------------------------------------------------------------
typedef struct			{	unsigned char		TxPower;
							unsigned char		RxAtt;
							unsigned char		Mode;
							unsigned short		WindowSize;
							unsigned short		Volume;
							unsigned char		FlagUseFFT;
							unsigned char		SoundSource3H;	// 0-2, !0-3
							unsigned char		FlagSleep;
						} SParams;

//#pragma pack(push,1)
typedef struct {
				unsigned char Version;		// current version - 2
				unsigned char reserved1[3];

				unsigned long Tp;			// period, if==0 to slave (no Tp generation)
				unsigned long tdst;			// start delay after Tp

				unsigned long trx2;			// H2 receiver on time
				unsigned long trx3;			// H3 receiver on time

				unsigned long ttxon;		// transmiter powerup
				unsigned long ttxoff;		// transmiter powerdown
				unsigned long tgon;			// transmiter gate on
				unsigned long tgoff;		// transmiter gate off

				unsigned long trr;			// strobe read zero level
				unsigned long trd;			// strobe read signal level
				} STimeDiagram;

typedef struct {
				unsigned long	TIM_Frequence;
				unsigned long 	EntryCountEADC;
				unsigned long 	StartEADC[2];
				unsigned long 	EndEADC[2];
				unsigned long 	StartProcess;
				unsigned long 	EndProcess;
				unsigned long 	Process_mS;
				unsigned char	CntUE_WhileProcess;
				} STimeExecution;

//#pragma pack(pop)

//---------------------------------------------------------------------------
class TNRL	{
			public:
			int rxc;
			SParams 	Params;
			unsigned char PowerOn;

			STimeDiagram	td;
			STimeExecution	te;

			TWinControl *Owner;

			TGroupBox	*GB;
			TCheckBox	*CB_Enable;
			TCheckBox	*CB_Fault;
			TEdit		*ED_Addr;
			TUpDown		*UD_Addr;
			TTrackBar	*TB_H2;
			TTrackBar	*TB_H3;
			TLabel		*LB_H2;
			TLabel		*LB_H3;
			TLabel		*LB_Max;
			TLabel		*LB_Min;
			TLabel		*LB_RxCnt;

            unsigned char Addr;
			void __fastcall OnAddrChange(TObject *Sender) { Addr=UD_Addr->Position;};

			void LoadConfigFrom(TIniFile *f, String s);
			void SaveConfigTo(TIniFile *f, String s);

			signed short H2,H3;
			void __fastcall OnTrackBarChange(TObject *Sender);
			void CreateControls(TWinControl * wc);
			void DestroyControls(void);

			void UpdateHint(void);
			void OnPackReceived(unsigned char *rxb, int rxs);

			TNRL();
			TNRL(TWinControl * wc);
			~TNRL();
			}  ;

#endif


