#include "HT66FV140.inc"
#include HT66FV140.hed 

PUBLIC	 _SYSTEM_INITIALIZATION
PUBLIC	 _CLRRAM
PUBLIC   _DAC_RAMP_UP
PUBLIC   _DAC_RAMP_DOWN
PUBLIC   _CHECK_PLAYVOICE_FINISH
                                           ;extra interrupt entry. 
codetiome0    .section    at   08H   'code'
 	CLR		WDT
	CLR		WDT2
	JMP 	_PLAY_SENTENCE_ISR		;Timer 0 Interrupt Service Routine
	
codetime1  .section    at   0CH   'code'	            
 	CLR		WDT
	CLR		WDT2
	JMP 	_PLAY_VOICE_ISR         ;Timer 1 Interrupt Service Routine( voice SamplingReat Timer ISR)
	
	
;==================================================================
; Name: check paly end
; Function: return  1: finish
;                   0: unfinish
;==================================================================
code2 .section	'code'
_CHECK_PLAYVOICE_FINISH proc
    MOV	A,00H
    SZ fSentencePlaying  ;;0 OVER
    RET
	SZ	fVoiceStandBy	
	MOV	A,01H
	RET
_CHECK_PLAYVOICE_FINISH ENDP   

