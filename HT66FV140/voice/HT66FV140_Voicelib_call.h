#define SystemFrequency 16000000  


#ifndef __HT66FV140_VOICELIB_CALL_H_
#define __HT66FV140_VOICELIB_CALL_H_

#define USE_MODIFY_SAMPLINGRATE 0	// =1:use MODIFY_SAMPLINGRATE() function


//define
asm("#define DACEN [071H].0");
asm("#define USVC [06FH]");

asm("#define C [0AH].0");
asm("#define EMI [010H].0");

asm	("#DEFINE T1ON [030H].3");


asm("#define T0ON [027H].3");
asm("#define PBS0 [05AH]");

asm("#define WDTC [04DH]");
asm("#define FHIDEN [20H].1");
asm("#define FSIDEN [20H].0");
asm("#define PAC  [13H]");
asm("#define PAPU [14H]");
asm("#define PBC  [1BH]");
asm("#define PBPU [1CH]");
asm("#define PCC  [50H]");
asm("#define PCPU [4EH]");


//
//PlaySentenNumH
asm	("extern PLAYSENTENNUMH:byte");
asm	("extern PLAYSENTENNUML:byte");

asm	("extern PLAYVOICENUML:byte");
asm	("extern PLAYVOICENUMH:byte");
asm	("extern VOLTMP:byte");

asm	("EXTERN  FINTHASBACKUP :BIT");
asm	("extern  FISMODIFYRATE :bit");


asm ("extern FSENTENCEPLAYING :bit");


/*********************************************/
// The functionS  can be C  call by user
/********************************************/
extern	void CLRRAM();
extern	void SYSTEM_INITIALIZATION();
extern	void DAC_RAMP_UP();
extern	void DAC_RAMP_DOWN();
extern	void PLAY_VOICE_INITIAL();
extern	void PLAY_SENTENCE_INITIAL();
extern  void STOP_PLAY();
extern  unsigned char CHECK_PLAYVOICE_FINISH();
void VOLUME_CHOICE(unsigned char vol);
void PLAY_VOICE(unsigned char Voicenumh,unsigned char Voicenuml,unsigned char vol_voice);
void PLAY_SENTENCE(unsigned char SentenceAddrH,unsigned char SentenceAddrL,unsigned char vol_sentence);
void PLAY_SENTENCE_INDEX(unsigned char SentenceIndexH,unsigned char SentenceIndexL,unsigned char vol_sentence);
void MODIFY_SAMPLINGRATE( unsigned int mSamplingRate );

void ENABLE_VDDIO();
void PAUSE();
void RESUME();
void SLEEP_INIT();


#endif
