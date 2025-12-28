#DEFINE	USE_PCM16_LIBRARY

;===========================================================================
;
; Voice Library Chioce File
;
;===========================================================================

IFNDEF	PCL
	#DEFINE	PCL [06H]
ENDIF

PUBLIC		_IS_USE_ADPCM4_LIBRARY
PUBLIC		_IS_USE_UPCM8_LIBRARY
PUBLIC		_IS_USE_PCM12_LIBRARY
PUBLIC		_IS_USE_PCM16_LIBRARY


PUBLIC		CHECK_VOICE_PLAY_WHAT
PUBLIC		CHECK_CONTROL_CODE

EXTERN		_ISR_RETURN		:NEAR

IFDEF		USE_ADPCM4_LIBRARY
	EXTERN 		_ADPCM4_PLAY_VOICE_DATA :NEAR
	EXTERN 		ADPCM4_JUDGE_CONTROL_CODE :NEAR
ENDIF

IFDEF 		USE_UPCM8_LIBRARY
	EXTERN 		_UPCM8_PLAY_VOICE_DATA :NEAR
	EXTERN 		UPCM8_JUDGE_CONTROL_CODE :NEAR
ENDIF

IFDEF 		USE_PCM12_LIBRARY
	EXTERN 		_PCM12_PLAY_VOICE_DATA :NEAR
	EXTERN 		PCM12_JUDGE_CONTROL_CODE :NEAR
ENDIF

IFDEF 		USE_PCM16_LIBRARY
	EXTERN 		_PCM16_PLAY_VOICE_DATA :NEAR
	EXTERN 		PCM16_JUDGE_CONTROL_CODE :NEAR
ENDIF


;******************************************************************
;
; Check What Library Is Use
;
;******************************************************************
LibraryIsUseCode	.SECTION	'CODE'

;==================================================================
; Name: _IS_USE_ADPCM4_LIBRARY
; Function:
;==================================================================
_IS_USE_ADPCM4_LIBRARY PROC

IFDEF		USE_ADPCM4_LIBRARY
		RET		A,1
ELSE
		RET		A,0
ENDIF

_IS_USE_ADPCM4_LIBRARY ENDP
;==================================================================
; Name: _IS_USE_UPCM8_LIBRARY
; Function:
;==================================================================
_IS_USE_UPCM8_LIBRARY PROC

IFDEF 		USE_UPCM8_LIBRARY
		RET		A,1
ELSE
		RET		A,0
ENDIF

_IS_USE_UPCM8_LIBRARY ENDP
;==================================================================
; Name: _IS_USE_PCM12_LIBRARY
; Function:
;==================================================================
_IS_USE_PCM12_LIBRARY PROC

IFDEF 		USE_PCM12_LIBRARY
		RET		A,1
ELSE
		RET		A,0
ENDIF

_IS_USE_PCM12_LIBRARY ENDP
;==================================================================
; Name: _IS_USE_PCM16_LIBRARY
; Function:
;==================================================================
_IS_USE_PCM16_LIBRARY PROC

IFDEF 		USE_PCM16_LIBRARY
		RET		A,1
ELSE
		RET		A,0
ENDIF

_IS_USE_PCM16_LIBRARY ENDP

;******************************************************************
;
; Library Check What To Do Next
;
;******************************************************************
CheckChoiceCode	.SECTION	AT	000583H		'CODE'

;==================================================================
; Name: CHECK_CONTROL_CODE
; Function:
;==================================================================
CHECK_CONTROL_CODE PROC

		ADDM	A, PCL
		
IFDEF		USE_ADPCM4_LIBRARY
	JMP		ADPCM4_JUDGE_CONTROL_CODE	; 00H - judge HT-ADPCM4 control code
ELSE
	JMP		_ISR_RETURN
ENDIF

IFDEF 		USE_UPCM8_LIBRARY
	JMP		UPCM8_JUDGE_CONTROL_CODE	; 01H - judge HT-UPCM8 control code
ELSE
	JMP		_ISR_RETURN
ENDIF

IFDEF 		USE_PCM12_LIBRARY
	JMP		PCM12_JUDGE_CONTROL_CODE	; 02H - judge HT-PCM12 control code
ELSE
	JMP		_ISR_RETURN
ENDIF

IFDEF 		USE_PCM16_LIBRARY
	JMP		PCM16_JUDGE_CONTROL_CODE	; 03H - judge HT-PCM16 control code
ELSE
	JMP		_ISR_RETURN
ENDIF

CHECK_CONTROL_CODE ENDP

;==================================================================
; Name: CHECK_VOICE_PLAY_WHAT
; Function:
;==================================================================
CHECK_VOICE_PLAY_WHAT PROC

		ADDM	A, PCL
		
IFDEF		USE_ADPCM4_LIBRARY
	JMP		_ADPCM4_PLAY_VOICE_DATA		; 00H - play HT-ADPCM4 voice
ELSE
	JMP		_ISR_RETURN
ENDIF

IFDEF 		USE_UPCM8_LIBRARY
	JMP		_UPCM8_PLAY_VOICE_DATA		; 01H - play HT-UPCM8 voice
ELSE
	JMP		_ISR_RETURN
ENDIF

IFDEF 		USE_PCM12_LIBRARY
	JMP		_PCM12_PLAY_VOICE_DATA		; 02H - play HT-PCM12 voice
ELSE
	JMP		_ISR_RETURN
ENDIF

IFDEF 		USE_PCM16_LIBRARY
	JMP		_PCM16_PLAY_VOICE_DATA		; 03H - play HT-PCM16 voice
ELSE
	JMP		_ISR_RETURN
ENDIF

CHECK_VOICE_PLAY_WHAT ENDP


