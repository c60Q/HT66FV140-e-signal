#include "HT66FV140.h"
#include "HT66FV140_voicelib_call.h"
#include "HT66FV140_IIC.h"

void main()
{
	GCC_CLRWDT();
	GCC_CLRWDT2();	
	CLRRAM(); //Clear all RAM banks
	SYSTEM_INITIALIZATION(); //System initialization
	IIC_Slave_Init();	
	DAC_RAMP_UP(); //Open DAC and do ramp up
	PLAY_VOICE(0,0,5);	 	 	 	 	 	 //Play	the	ffrst	audio,	volume	is	5
	while(!CHECK_PLAYVOICE_FINISH());		 //Wait	play	voice	ffnish
	DAC_RAMP_DOWN(); //Close DAC and do ramp down
	
	while(1)
	{
	GCC_CLRWDT();
	GCC_CLRWDT2();
	cmdProcess();
	}
}