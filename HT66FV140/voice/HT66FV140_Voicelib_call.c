
#include "HT66FV140_Voicelib_call.h"

static volatile unsigned char TM1AL __attribute__ ((at(0x34)));
static volatile unsigned char TM1AH __attribute__ ((at(0x35)));

/**********************************************/
// Name: _MODIFY_SAMPLINGRATE
// Function :modify sampling rate (only for _PLAY_VOICE)
// Input:
//  mSamplingRate: the specified sampling rate
/**********************************************/
#if (USE_MODIFY_SAMPLINGRATE == 1)
void MODIFY_SAMPLINGRATE( unsigned int mSamplingRate )
{
	
	asm	("CLR  FINTHASBACKUP");
	asm	("SZ   T1ON");
	asm	("SET  FINTHASBACKUP");
	asm	("CLR  T1ON");
	
	TM1AL = ((SystemFrequency/4/mSamplingRate)&0xFF);
	TM1AH = (((SystemFrequency/4/mSamplingRate)>>8)&0xFF);
	
	asm	("SET  FISMODIFYRATE");
	asm	("SZ   FINTHASBACKUP");
	asm	("SET  T1ON");
}
#endif

/**********************************************/
//Function :play voice
//Input:
//  Voicenumh: voice index (High byte)
//  Voicenuml: voice index (Low byte)
//  vol_voice: voice volume
/**********************************************/
void PLAY_VOICE(unsigned char Voicenumh,unsigned char Voicenuml,unsigned char vol_voice)
{	
	asm ("mov a,%0"::"m"(Voicenumh));
	asm ("lmov PLAYVOICENUMH,a");
	asm ("mov a,%0":"=m"(Voicenuml));
	asm ("lmov PLAYVOICENUML,a");
	
	asm("MOV	a,%0":"=m"(vol_voice));
	asm("MOV	VOLTMP,A");
	asm("SUB	A,13");
	asm("SZ	 	C");
	asm("JMP	$+7");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("RL		VOLTMP");
	asm("RL		VOLTMP");
	asm("MOV	A,05CH");
	asm("ADDM	A,VOLTMP");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("MOV	A,VOLTMP");
	
	asm ("SNZ   DACEN"); 
    asm ("jmp   $+3");
    asm ("OR   A,80H");
    asm ("MOV  USVC,A");
    asm ("SET   DACEN");
    
	PLAY_VOICE_INITIAL();
	asm ("SET   EMI");
}
/**********************************************/
//Function :play sentence
//Input:
//  SentenceAddrH: sentence address (High byte)
//  SentenceAddrL: sentence address (Low byte)
//  vol_sentence: sentence volume
/**********************************************/
void PLAY_SENTENCE(unsigned char SentenceAddrH,unsigned char SentenceAddrL,unsigned char vol_sentence)
{
    asm ("mov a,%0"::"m"(SentenceAddrH));
	asm ("lmov PLAYSENTENNUMH,a");
	asm ("mov a,%0":"=m"(SentenceAddrL));
	asm ("lmov PLAYSENTENNUML,a");
	
	asm("MOV	a,%0":"=m"(vol_sentence));
	asm("MOV	VOLTMP,A");
	asm("SUB	A,13");
	asm("SZ	 	C");
	asm("JMP	$+7");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("RL		VOLTMP");
	asm("RL		VOLTMP");
	asm("MOV	A,05CH");
	asm("ADDM	A,VOLTMP");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("MOV	A,VOLTMP");
	
	asm ("SNZ   DACEN"); 
    asm ("jmp   $+3");
    asm ("OR   A,80H");
    asm ("MOV  USVC,A");
    asm ("SET   DACEN");
    
	PLAY_SENTENCE_INITIAL();
}


/**********************************************/
//Function :play sentence
//Input:
//  SentenceIndexH: sentence index (High byte)
//  SentenceIndexL: sentence index (Low byte)
//  vol_sentence: sentence volume
/**********************************************/
void PLAY_SENTENCE_INDEX(unsigned char SentenceIndexH,unsigned char SentenceIndexL,unsigned char vol_sentence)
{
    
	asm ("mov a,%0":"=m"(SentenceIndexL));
	asm ("LMOV PLAYSENTENNUML,a");
	asm ("mov a,%0":"=m"(SentenceIndexH));
	asm ("LMOV PLAYSENTENNUMH,a");
	
	asm("SET  C");
	asm("LMOV A,PLAYSENTENNUML");
	asm("SUB A,1");
	asm("LMOV PLAYSENTENNUML,A");
	asm("SNZ C");
	asm("LDEC PLAYSENTENNUMH");
	
	asm ("CLR C");
	asm ("LRLC PLAYSENTENNUML");
	asm ("LRLC PLAYSENTENNUMH");	
	
	asm ("MOV A,01H");
	asm ("LADDM A,PLAYSENTENNUMH");
	
	asm("MOV	a,%0":"=m"(vol_sentence));
	asm("MOV	VOLTMP,A");
	asm("SUB	A,13");
	asm("SZ	 	C");
	asm("JMP	$+7");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("RL		VOLTMP");
	asm("RL		VOLTMP");
	asm("MOV	A,05CH");
	asm("ADDM	A,VOLTMP");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("MOV	A,VOLTMP");
	
	asm ("SNZ   DACEN"); 
    asm ("jmp   $+3");
    asm ("OR   A,80H");
    asm ("MOV  USVC,A");
    asm ("SET   DACEN");
    
	PLAY_SENTENCE_INITIAL();
}

/**********************************************/
//Function :volume change
//Input:
//  vol: voice index 
/**********************************************/
void VOLUME_CHOICE(unsigned char vol)
{
	asm ("mov a,%0"::"m"(vol));
	asm("MOV	VOLTMP,A");
	asm("SUB	A,13");
	asm("SZ	 	C");
	asm("JMP	$+7");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("RL		VOLTMP");
	asm("RL		VOLTMP");
	asm("MOV	A,05CH");
	asm("ADDM	A,VOLTMP");
	asm("MOV	A,07FH");
	asm("ANDM	A,VOLTMP");
	asm("MOV	A,VOLTMP");
	
	asm ("SNZ   DACEN"); 
    asm ("jmp   $+3");
    asm ("OR   A,80H");
    asm ("MOV  USVC,A");
    asm ("SET   DACEN");
	
}


/**********************************************/
//Function :enable vddio
//Input:
/**********************************************/
void ENABLE_VDDIO()
{
	asm("MOV A,PBS0");
	asm("OR	A,03H");	
	asm("MOV PBS0,A");
}


/**********************************************/
//Function :pause play 
//Input:
/**********************************************/
void PAUSE()
{
	asm("SZ FSENTENCEPLAYING");	
	asm("CLR T0ON");
	asm("CLR T1ON");
}



/**********************************************/
//Function :resume play 
//Input:
/**********************************************/
void RESUME()
{
	asm("SZ FSENTENCEPLAYING");	
	asm("SET T0ON");
	asm("SET T1ON");			
}


/**********************************************/
//Function :init before process sleep mode 
//Input:
/**********************************************/
void  SLEEP_INIT()
{
	asm("MOV A,0A8H");              //DISABLE WDT
    asm("MOV WDTC,A");
     
    asm("MOV A,0FFH");
    asm("MOV PAC,A");
    asm("MOV PAPU,A");
     
    asm("MOV PBC,A");
    asm("MOV PBPU,A");
     
    asm("MOV PCC,A");
    asm("MOV PCPU,A");
                 
    STOP_PLAY()      ;
    DAC_RAMP_DOWN()  ;
    asm("CLR FHIDEN");
    asm("CLR FSIDEN");	
}












