//---------------------------------------------------------------------------

#ifndef serialH
#define serialH

#include <tchar.h>

//---------------------------------------------------------------------------
#define DEFAULT_BPS		57600
#define HS_BPS			921600



//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void US_Init(void);
bool US_Start(_TCHAR * comm, unsigned long bps);
void US_PureBuffers(void);
bool US_Close(void);
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool US_SendPack(unsigned char *buf, unsigned char size);
int US_ReadPack(unsigned char *dst, int size_dst); // return 0-no pack or >0 size
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
/*unsigned long Pult_GetVersion(unsigned char *dt, unsigned char *sv, unsigned char *tv);
unsigned long Pult_GetParam(void);
unsigned long Pult_SetParam(void);
unsigned long Pult_GetDataDB( signed short *H2, signed short *H3);
unsigned long Pult_SetMode( unsigned char Mode );
unsigned long Pult_GetExtParam (void);
unsigned long Pult_SetExtParam (void);

unsigned long Pult_GetFile(unsigned char ft);

unsigned long Pult_GetTiming (void);
unsigned long Pult_SetTiming (void);

unsigned long Pult_SetBPS (unsigned long bps);


//---------------------------------------------------------------------------
#define SET_MODE	0x06
#define GET_PARAM	0x07
#define SET_PARAM	0x08
#define GET_DATA	0x09
#define GET_DATA_DB	0x0A
#define GET_EPARAM	0x0B
#define SET_EPARAM	0x0C
#define GET_VERSION	0x10
#define GET_FILE	0x11
#define RX_FILE		0x12
#define GET_TIMING	0x13
#define SET_TIMING	0x14
#define SET_BPS		0x15
#define CFG_HOST	0x05


// form tool.h
#define FRT_USAMPLE_SINGLE			0x01
#define FRT_USAMPLE_DUAL			0x02
#define FRT_COMPLEX_FLOAT			0x03
#define FRT_FLOAT					0x04
#define FRT_USAMPLE_DUAL_FLOAT		0x05
#define FRT_USAMPLE_SINGLE_FLOAT	0x06
#define FRT_LONG					0x07
#define FRT_ULONG					0x08


// from modes.h
typedef union	{
				struct	{
						signed long Re2;
						signed long Im2;
						signed long Re3;
						signed long Im3;
						} DualChanel;

				struct	{
						signed long Re;
						signed long Im;
						signed long Reserved0;
						signed long Reserved1;
						} SingleChanel;

				struct	{
						float Re2;
						float Im2;
						float Re3;
						float Im3;
						} DualChanelF;

				struct	{
						float Re;
						float Im;
						float Reserved0;
						float Reserved1;
						} SingleChanelF;

				signed long	Array[4];

				float		ArrayF[4];

				}USample;

*/
//---------------------------------------------------------------------------


#endif
