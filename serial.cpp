//---------------------------------------------------------------------------

#include <vcl.h>
#include <math.h>
#include <tchar.h>
#pragma hdrstop

#include "MForm.h"

#pragma hdrstop

#include "serial.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

//=========================================================== USART Pult =============================================================
// Format packet (FE, Escape coded data, Escape coded CRC byte, FD)
// Escape coding FF-Esc, >=FD coded (FD and FE reserved for flow control)
// unsigned char CRC = (unsigned char)data[0]+...+(unsigned char)data[n-1]

#define PULT_MAX_PACKET_SIZE 10000

HANDLE US_Handle;

unsigned char US_RxBuf[PULT_MAX_PACKET_SIZE+8];
int US_RxCount;

unsigned char US_PackBuf[PULT_MAX_PACKET_SIZE+8];
int US_PackCount;							// 0 - receive stop; >0 - start rx ;
unsigned char US_PackEsc;
unsigned char US_PackCRC;



//---------------------------------------------------------------------------
void US_Init(void)
{
	US_Handle=INVALID_HANDLE_VALUE;

	US_RxCount=0;
	US_PackEsc=0;
	US_PackCount=0;
	US_PackCRC=0;

}
//---------------------------------------------------------------------------
bool US_Start(_TCHAR * comm, unsigned long bps)
{
TCHAR szDevices[MAXWORD];
COMMCONFIG cc;
COMMTIMEOUTS ct;
unsigned long i;

	US_Close();

	US_RxCount=0;
	US_PackEsc=0;
	US_PackCount=0;
	US_PackCRC=0;

	_tcscpy(szDevices,TEXT("\\\\.\\"));
	_tcscat(szDevices,comm);
	US_Handle = CreateFile(szDevices,GENERIC_WRITE|GENERIC_READ,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);

	i=cc.dwSize=sizeof(COMMCONFIG);
	cc.wVersion=1;
	if(GetCommConfig(US_Handle,&cc,&i)==false) return false;
	BuildCommDCB(_TEXT("baud=57600 parity=N data=8 stop=2"),&cc.dcb);
//	BuildCommDCB(_TEXT("baud=115200 parity=N data=8 stop=2"),&cc.dcb);

	cc.dcb.BaudRate=bps;
	cc.dcb.fParity = FALSE;
	//cc.dcb.Parity = 1; || cc.dcb.Parity = 2;
	cc.dcb.ByteSize=8;
	cc.dcb.fOutxCtsFlow = FALSE;
	cc.dcb.fOutxDsrFlow = FALSE;
	cc.dcb.fDtrControl = DTR_CONTROL_DISABLE;
	cc.dcb.fDsrSensitivity = FALSE;
	cc.dcb.fTXContinueOnXoff = false;
	cc.dcb.fOutX = FALSE;
	cc.dcb.fInX = FALSE;
	cc.dcb.fErrorChar = FALSE;
	cc.dcb.fNull = FALSE;
	cc.dcb.fRtsControl = RTS_CONTROL_DISABLE;
	cc.dcb.fAbortOnError = FALSE;

	cc.dwProviderSubType=NULL;
	cc.dwProviderOffset=0;
	cc.dwProviderSize=0;
	cc.wcProviderData[0]=NULL;
	if(SetCommConfig(US_Handle,&cc,sizeof(COMMCONFIG))==false) return false;
	if(GetCommTimeouts(US_Handle,&ct)==false) return false;
	ct.ReadIntervalTimeout=0;         // 0
	ct.ReadTotalTimeoutMultiplier=0;  // 0
	ct.ReadTotalTimeoutConstant=1;  // 400
	ct.WriteTotalTimeoutConstant=0;
	if(SetCommTimeouts(US_Handle,&ct)==false) return false;

return US_Handle!=INVALID_HANDLE_VALUE?true:false;
}
//---------------------------------------------------------------------------
void US_PureBuffers(void)
{
	if(US_Handle!=INVALID_HANDLE_VALUE)
		{
		PurgeComm(US_Handle,PURGE_RXABORT|PURGE_RXCLEAR|PURGE_TXABORT|PURGE_TXCLEAR);
		FlushFileBuffers(US_Handle);
		}
}
//---------------------------------------------------------------------------
bool US_Close(void)
{
	if(US_Handle!=INVALID_HANDLE_VALUE)
		{
		CloseHandle(US_Handle); US_Handle=INVALID_HANDLE_VALUE;
		}
return true;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool US_SendPack(unsigned char *buf, unsigned char size)
{
unsigned char txbuf[640];
unsigned char crc;
unsigned char i,n;
DWORD dw;

	if(US_Handle==INVALID_HANDLE_VALUE) return false;

	crc=0;
	txbuf[0]=0xFE; n=1;

	for(i=0;i<size;i++)
		{
		if(buf[i]>=0xFD)	{ txbuf[n++]=0xFF;  txbuf[n++]=buf[i]^0xFF;	}
					else	{ 					txbuf[n++]=buf[i];		}
		crc=crc+buf[i]+(unsigned char)1;
		}

	if( crc>=0xFD )	{ txbuf[n++]=0xFF;	txbuf[n++]= crc^0xFF;	}
			else	{ 					txbuf[n++]= crc;		}

	txbuf[n++]=0xFD;

return WriteFile(US_Handle, txbuf, n, &dw, NULL);
}
//---------------------------------------------------------------------------
int US_ReadPack(unsigned char *dst, int size_dst) // return 0-no pack or >0 size
{
DWORD dw;
unsigned char buf[5000];
int i,j,res;
unsigned char inbyte;

	if(US_Handle==INVALID_HANDLE_VALUE) return 0;

	if(ReadFile(US_Handle,buf,4000,&dw,NULL)==true)
		{
		for(i=0;i<(int)dw;i++) { US_RxBuf[US_RxCount]=buf[i]; US_RxCount++; if(US_RxCount>=PULT_MAX_PACKET_SIZE) break;}
		}

	res=0;
	for(i=0;i<US_RxCount;i++)
		{
		inbyte =  US_RxBuf[i];


		if(US_PackCount==0) // if receiv stop
			{
			if(inbyte==0xFE)// Start pack
				{
				US_PackCount=1;												//Start Rx
				US_PackEsc=0;
				US_PackCRC=0;
				}
			}
		   else // if receiv start
			{
			switch(inbyte)
				{
				case 0xFE:	// Restart pack
							US_PackCount=1;									//Start Rx
							US_PackEsc=0;
							US_PackCRC=0;
							break;

				case 0xFF:	// Esc code
							if(US_PackEsc==0)	US_PackEsc=1;
										else	US_PackCount=0;				// abort rx if bad esc chain
							break;

				case 0xFD:	// EOP
							if( US_PackCount>2	 					&&		// Recived size > 1+crc
								US_PackCount<=PULT_MAX_PACKET_SIZE	&&		// Recived size correct
								US_PackEsc==0						  )		// Good esc chain
									{
									unsigned char crc = US_PackCRC-US_PackBuf[US_PackCount-1]-1;
									if(crc==US_PackBuf[US_PackCount-1]) // Check CRC
										{
										if(US_PackCount>size_dst) US_PackCount=size_dst;
										for(j=1;j<US_PackCount;j++) dst[j-1]=US_PackBuf[j];
										res=US_PackCount-2;
										}
									}
							US_PackCount=0; // stop rx
							break;

				default:	// Data
							if(US_PackEsc==0)
								{
								US_PackBuf[US_PackCount]=inbyte;
								US_PackCRC=US_PackCRC+inbyte+(unsigned char)1;
								}
							   else
								{
								if(inbyte<=2)
									{																	// good escape code
									US_PackEsc=0;
									US_PackBuf[US_PackCount]=inbyte^0xFF;
									US_PackCRC=US_PackCRC+(inbyte^0xFF)+(unsigned char)1;
									}
								   else	US_PackCount=0;													// abort rx if bad esc code
								}

							US_PackCount++;
							if(US_PackCount>(PULT_MAX_PACKET_SIZE+1))	US_PackCount=0;					// Packet very long, abort rx
							break;

				} // switch(inbyte)
			} // if rx start

		if(res!=0) break;
		} //process recived


	for(j=0;j<(US_RxCount-i);j++) US_RxBuf[j] = US_RxBuf[i+j];
	US_RxCount=j;

return res;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
/*void Pult_OnRxFile(unsigned char len, unsigned char *buf)
{
	Form1->OnFile(len,buf);
}
//---------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------
unsigned long  Pult_GetVersion(unsigned char *dt, unsigned char *sv, unsigned char *tv)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=GET_VERSION;
	Pult_SendPack(buf,2);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=4 && len!=5) || (buf[1]!=(0x80|GET_VERSION)) )		return 10;

	if(len==4)	Form1->Label_Ver->Caption	= (AnsiString)_TEXT("Device type: ") + (AnsiString)(int)buf[2] + (AnsiString)_TEXT("  Software: ") + (AnsiString)(int)buf[3];
		else	Form1->Label_Ver->Caption	= (AnsiString)_TEXT("Device type: ") + (AnsiString)(int)buf[2] + (AnsiString)_TEXT("  Software: ") + (AnsiString)(int)buf[3] + (AnsiString)_TEXT("  Tool: ") + (AnsiString)(int)(buf[4]&0x0F);

	if(dt!=NULL) *dt=buf[2];
	if(sv!=NULL) *sv=buf[3];
	if(tv!=NULL) { if(len==5) *tv=buf[4]; else if(buf[3]>=2) *tv=1; else *tv=0;  }

	return 0;
};
//-----------------------------------------------------------------------------------------------------------------
unsigned long  Pult_GetParam(void)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=GET_PARAM;
	Pult_SendPack(buf,2);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len<11) || (buf[1]!=(0x80|GET_PARAM)) ) return 10;

	Form1->Label_DefaultPow300->Caption	=(int)buf[2];
	Form1->Label_DefaultPow20k->Caption	=(int)buf[3];
	//*sleep 			=buf[4];
	Form1->ComboBox_Mode->ItemIndex 	= (int)(buf[5]<=2?buf[5]:2);// Mode	0-300,1-20k,2-1k
	Form1->ComboBox_Pow->ItemIndex		= (int)buf[6]>=Form1->ComboBox_Pow->Items->Count?-1:(int)buf[6]; //pow
	if((int)buf[6]>=Form1->ComboBox_Pow->Items->Count ) Form1->ComboBox_Pow->Text=(int)buf[6];
												   else Form1->ComboBox_Pow->ItemIndex=(int)buf[6];
	if((int)buf[7]>=Form1->ComboBox_ATT->Items->Count ) Form1->ComboBox_ATT->Text=(int)buf[7];
												   else Form1->ComboBox_ATT->ItemIndex=(int)buf[7];
	Form1->ComboBox_SndSrc->ItemIndex = buf[8]==0?0:1;
	if((int)buf[9]>=Form1->ComboBox_ProcBufSize->Items->Count )  Form1->ComboBox_ProcBufSize->Text=(int)pow(2.,(double)buf[9]);
															else Form1->ComboBox_ProcBufSize->ItemIndex=(int)buf[9];
	Form1->UpDown_Vol->Position=(int)buf[10];
	Form1->ComboBox_Processing->ItemIndex=len>11?(buf[11]==0?0:1):0;

	if(buf[4]==0) // !sleep
		{
		// start Listen
		Form1->ComboBox_Mode->ItemIndex 	= 1;// Mode20k
		Form1->ComboBox_Pow->ItemIndex		= 0;// Tx pow - off
		Form1->ComboBox_ATT->ItemIndex		= 0;// att 0
		}


	return 0;
};
//-----------------------------------------------------------------------------------------------------------------
unsigned long  Pult_SetParam( void )
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0] = Form1->RemoteHostAddr;
	buf[1] = SET_PARAM;

	buf[2] = (unsigned char)(Form1->ComboBox_Pow->ItemIndex>0?Form1->ComboBox_Pow->ItemIndex:0);			//pow
	buf[3] = (unsigned char)(Form1->ComboBox_ATT->ItemIndex>0?Form1->ComboBox_ATT->ItemIndex:0);			//att


	buf[4] = (unsigned char)(	(Form1->ComboBox_Mode->ItemIndex>0 &&	\
								 Form1->ComboBox_Mode->ItemIndex<=3) ?	\
															  Form1->ComboBox_Mode->ItemIndex:0);			//mode 0-300,1-20k,2-1k,3-VII

	buf[5] = (unsigned char)(Form1->ComboBox_ProcBufSize->ItemIndex>0?Form1->ComboBox_ProcBufSize->ItemIndex:0);//bsize
	buf[6] = (unsigned char)(Form1->UpDown_Vol->Position);				   									//vol
	buf[7] = (unsigned char)(Form1->ComboBox_SndSrc->ItemIndex!=0?1:0);	   									//Ngrm
	buf[8] = (unsigned char)(Form1->ComboBox_Processing->ItemIndex!=0?1:0);									//sred/fft

	Pult_SendPack(buf,9);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=2) || (buf[1]!=(0x80|SET_PARAM)) )	return 10;

	return 0;
};
//-----------------------------------------------------------------------------------------------------------------
unsigned long  Pult_GetDataDB( signed short *H2, signed short *H3)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;
wchar_t str[256];
float vbat;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=GET_DATA_DB;

	Pult_SendPack(buf,2);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE))
		 {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=7) || (buf[1]!=(0x80|GET_DATA_DB)) )	return 10;

	memcpy(H2 ,&buf[2],sizeof(unsigned short));
	memcpy(H3 ,&buf[4],sizeof(unsigned short));

	vbat=(float)(buf[6]&0x7F) /10.;
	Form1->Label_VBat->Caption = Format(_TEXT("%.1f B"), ARRAYOFCONST((vbat)));
	if(buf[6]&0x80) Form1->Label_VBat->Caption += (AnsiString) _TEXT("is LOW");
	return 0;
}
//-----------------------------------------------------------------------------------------------------------------
unsigned long Pult_SetMode( unsigned char Mode ) //ok
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=SET_MODE;
	buf[2]=Mode;

	Pult_SendPack(buf,3);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=3) || (buf[1]!=(0x80|SET_MODE)) ) return 10;

	return 0;
}
//-----------------------------------------------------------------------------------------------------------------
unsigned long Pult_SetExtParam (void)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=SET_EPARAM;
	buf[2]=(unsigned char)Form1->Edit_Kth2->Text.ToInt();
	buf[3]=(unsigned char)Form1->Edit_Kth3->Text.ToInt();

	Pult_SendPack(buf,4);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=2) || (buf[1]!=(0x80|SET_EPARAM)) ) return 10;

	return 0;
}
//-----------------------------------------------------------------------------------------------------------------
unsigned long Pult_GetExtParam (void)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=GET_EPARAM;
	Pult_SendPack(buf,2);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=4) || (buf[1]!=(0x80|GET_EPARAM)) ) return 10;

	Form1->UpDown_Kthesh2->Position=(int)buf[2];
	Form1->UpDown_Kthesh3->Position=(int)buf[3];

return 0;
}
//-----------------------------------------------------------------------------------------------------------------
unsigned long Pult_GetFile(unsigned char ft)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=GET_FILE;
	buf[2]=ft;
	Pult_SendPack(buf,3);

	len=0; t=GetTickCount()+300;

	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=7) || (buf[1]!=(0x80|GET_FILE)) ) return 10;


	Form1->FileRecordType=buf[3];
	Form1->FileRecordCount=(unsigned short)buf[4] | ((unsigned short)buf[5]<<8);
	Form1->FileBufCount=buf[6];

	if( Form1->FileRecordType==FRT_USAMPLE_SINGLE ||
		Form1->FileRecordType==FRT_USAMPLE_DUAL 	)	t=4*sizeof(long);
	else if(Form1->FileRecordType==FRT_COMPLEX_FLOAT)	t=2*sizeof(float);
	else if(Form1->FileRecordType==FRT_FLOAT)			t=sizeof(float);
	else t=1;
	Form1->FileSize=Form1->FileBufCount * Form1->FileRecordCount * (int)t;


	if(Form1->FileSize>FILE_MAX_SIZE) Form1->FileSize=FILE_MAX_SIZE;
	Form1->FileCount=0;

return 0;
}
//---------------------------------------------------------------------------
unsigned long Pult_GetTiming (void)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len,wps;
unsigned long t;
STimeDiagram td;
STimeExecution te;


	buf[0]=Form1->RemoteHostAddr;
	buf[1]=GET_TIMING;
	Pult_SendPack(buf,2);

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;

	len=len - (2+sizeof(STimeDiagram));
	if( buf[1]!=(0x80|GET_TIMING) ) return 10;

	if( len==sizeof(STimeExecution) )
		{
		memcpy(&td,&buf[2],sizeof(STimeDiagram));
		memcpy(&te,&buf[2+sizeof(STimeDiagram)],sizeof(STimeExecution));
		}
	else if( len==sizeof(STimeExecution_Old) )
		{
		STimeExecution_Old teo;

		memcpy(&td,&buf[2],sizeof(STimeDiagram));
		memcpy(&teo,&buf[2+sizeof(STimeDiagram)],sizeof(STimeExecution_Old));
		memcpy(&te,&teo,sizeof(STimeExecution_Old));
		te.Process_mS=0;
		te.CntUE2_WhileProcess = teo.CntUE2_WhileProcess;
		}
	else return 10;

	FormTimeDiagram->ShowTimeDiagram(&td,&te);

return 0;
}
//-----------------------------------------------------------------------------------------------------------------
unsigned long Pult_SetTiming (void)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;
STimeDiagram td;

	FormTimeDiagram->GetTimeDiagram(&td);

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=SET_TIMING;
	memcpy(&buf[2],&td,sizeof(STimeDiagram));

	Pult_SendPack(buf,2+sizeof(STimeDiagram));

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=2) || (buf[1]!=(0x80|SET_TIMING)) ) return 10;

return 0;
}
//-----------------------------------------------------------------------------------------------------------------
unsigned long Pult_SetBPS (unsigned long bps)
{
unsigned char buf[PULT_MAX_PACKET_SIZE+1],len;
unsigned long t;

	buf[0]=Form1->RemoteHostAddr;
	buf[1]=SET_BPS;
	memcpy(&buf[2],&bps,sizeof(long));

	Pult_SendPack(buf,2+sizeof(long));

	len=0; t=GetTickCount()+300;
_cnt_wait:
	while((len=Pult_ReadPack(buf,PULT_MAX_PACKET_SIZE))==0)
		if(GetTickCount()>t) return 2;
	if(len>0 && buf[1]==(0x80|RX_FILE)) {Pult_OnRxFile(len,buf); goto _cnt_wait; }

	if(Form1->RemoteHostAddr!=0 && Form1->RemoteHostAddr!=buf[0])      return 11;
	if( (len!=2) || (buf[1]!=(0x80|SET_BPS)) ) return 10;

return 0;
}
  */
