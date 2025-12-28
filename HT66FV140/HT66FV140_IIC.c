#include "HT66FV140_IIC.h"
#include "HT66FV140_Voicelib_call.h"

IIC_INFO iicInfoStruct = {0};
VOICE_INFO voiceInfo = {0};
CMD_TYPE cmdType = {0};

void IIC_Slave_Init(void) //I2C總線初始化
{

	_pcs02 = 1;	 //PC1→SCL
	_pcs03 = 0;
	
	_pcs04 = 1;  //PC2→SDA
	_pcs05 = 0;
		
	SCLC   = 1;  //input
	SDAC   = 1;	

	SCLPU  = 1;  //pull high
	SDAPU  = 1;		

	_sima   = IIC_DeviceAddr;////從機地址
	_simc0  = 0b11000110;   //選擇I2C從機，去抖動時間：2個時鐘週期，SIMEN=1
    _simtoc = 0b10111111;  //IIC超時使能
   
   
   
	_simf   = 0; //SIM中斷請求標誌位清零
	_sime   = 1; //SIM中斷使能
	_mf3f   = 0; //多功能中斷請求標誌位清零
	_mf3e   = 1; //多功能中斷使能
	_emi    = 1; //開啟總中斷
		
}


void __attribute((interrupt(0x14))) IIC_ISR(void)  //IIC 中斷服務程序
{
	unsigned char IIC_temp;
	static unsigned char txCnt=0;
	static unsigned char rxCnt=0;		
	static unsigned char checksum=0;
	static unsigned char txLen, rxLen;

	if(!_simtof)  // 超時
	{
		if(_haas)   //地址匹配//_haas=1,address match trig interrupt	
		{
		
			if(_srw)  //從機處於發送模式，（從機讀/寫標誌位）//srw=1:slave in transfer mode
			{
				_htx = 1;	
				txCnt = 0;
				txLen = iicInfoStruct.txBuffer[0];
				iicInfoStruct.txBuffer[0] = 0;	 
				_simd = txLen;  //發送第一筆數據 (數據長度)
				txCnt++;  			                       
			}
			else  //srw=0:slave in receive mode，從機接收模式
			{
				_htx = 0;
				_txak = 0;				
				
				IIC_temp = _simd;  //空讀（byte0為從機地址）
				rxCnt = 0;	//數據接收計數器
				checksum = 0;

			}
		}
		else	//_haas=0,data trig interrupt
		{
			if(_htx)  //從機處於發送模式,（從機發送/接收模式選擇位）//htx=1:slave in write state;
			{
				if(_rxak)  //從機沒有收到確認標誌位，總線接收確認標誌位//rxak=1:master stop receiving next byte,master releases scl bus
				{
					_htx = 0;
					_txak = 0;
					IIC_temp = _simd;  //進行一次無效的讀
				
				}	
				else //rxak=0:master wants to receive next byte;從機收到主機的ACK，繼續發送下一筆數據
				{ 
					if(txCnt <= txLen)
					{
						_simd = iicInfoStruct.txBuffer[txCnt];  //發送2~N筆數據
						iicInfoStruct.txBuffer[txCnt] = 0;
						txCnt++;
						if(txCnt > txLen)	
						{
							txCnt=0;		
						}							
					}
				}
			}
			else  //從機接收數據,并解析數據 //htx=0:slave in read state
			{
				// 接收數據	
				iicInfoStruct.rxBuffer[rxCnt] = _simd;	//接收byte0，數據長度	 
				if(rxCnt == 0)
				{				 				            			
					rxLen = iicInfoStruct.rxBuffer[0];  
					checksum = 0;  // 重置校验和计数器			 				
				}
				if(rxCnt < rxLen)
				{
					checksum += iicInfoStruct.rxBuffer[rxCnt];	
					rxCnt++;	 				 							
				}
				else if(rxCnt == rxLen)
				{
					
					if(iicInfoStruct.rxBuffer[rxLen] == (unsigned char)(~(checksum)))//Checksum取反後不是u8，不能直接和RX_Buffer比較
					{
						iicInfoStruct.checkSumErrorFlag = 0;
						switch (iicInfoStruct.rxBuffer[1])
						{
							case CMD_PLAY_VOICE:		//播放音頻
								{
									cmdType.playVoiceCmd = 1;
									voiceInfo.voiceNumH = iicInfoStruct.rxBuffer[2];
									voiceInfo.voiceNumL = iicInfoStruct.rxBuffer[3];
									voiceInfo.voiceVolume = iicInfoStruct.rxBuffer[4];
									iicInfoStruct.txBuffer[0] = 3;
									iicInfoStruct.txBuffer[1] = CMD_PLAY_VOICE;
									iicInfoStruct.txBuffer[2] = IIC_SUCESS;										
									iicInfoStruct.txBuffer[3] = (unsigned char)(~(iicInfoStruct.txBuffer[0] + iicInfoStruct.txBuffer[1] + iicInfoStruct.txBuffer[2]));										
																					
									break;
								}
							case CMD_STOP_PLAY:			//停止播放
								{
									cmdType.stopPlayCmd = 1;
									iicInfoStruct.txBuffer[0] = 3;
									iicInfoStruct.txBuffer[1] = CMD_STOP_PLAY;
									iicInfoStruct.txBuffer[2] = IIC_SUCESS;										
									iicInfoStruct.txBuffer[3] = (unsigned char)(~(iicInfoStruct.txBuffer[0] + iicInfoStruct.txBuffer[1] + iicInfoStruct.txBuffer[2]));										
																					
									break;
								}
							case CMD_VOLUME_SET:		//設置音量
								{
									cmdType.volumeSetCmd = 1;
									voiceInfo.voiceVolume = iicInfoStruct.rxBuffer[2];
									iicInfoStruct.txBuffer[0] = 3;
									iicInfoStruct.txBuffer[1] = CMD_VOLUME_SET;
									iicInfoStruct.txBuffer[2] = IIC_SUCESS;										
									iicInfoStruct.txBuffer[3] = (unsigned char)(~(iicInfoStruct.txBuffer[0] + iicInfoStruct.txBuffer[1] + iicInfoStruct.txBuffer[2]));										
																					
									break;
								}
							case CMD_CHECK_PLAY_FINISH:	//檢查是否播放完成
								{
									cmdType.checkPlayFinishCmd = 1;
									voiceInfo.voiceNumH = iicInfoStruct.rxBuffer[2];
									voiceInfo.voiceNumL = iicInfoStruct.rxBuffer[3];
									voiceInfo.voiceVolume = iicInfoStruct.rxBuffer[4];
									iicInfoStruct.txBuffer[0] = 3;
									iicInfoStruct.txBuffer[1] = CMD_CHECK_PLAY_FINISH;
									iicInfoStruct.txBuffer[2] = CHECK_PLAYVOICE_FINISH();										
									iicInfoStruct.txBuffer[3] = (unsigned char)(~(iicInfoStruct.txBuffer[0] + iicInfoStruct.txBuffer[1] + iicInfoStruct.txBuffer[2]));										
																					
									break;
								}
								
						}
					}
					else
					{
						iicInfoStruct.checkSumErrorFlag=1;
						iicInfoStruct.txBuffer[0] = 4;
						iicInfoStruct.txBuffer[1] = 0xaa;
						iicInfoStruct.txBuffer[2] = 0x55;
						iicInfoStruct.txBuffer[3] = IIC_CSERROR;										
						iicInfoStruct.txBuffer[4] = (unsigned char)(~(iicInfoStruct.txBuffer[0] + iicInfoStruct.txBuffer[1] + iicInfoStruct.txBuffer[2] + iicInfoStruct.txBuffer[3]));											
					}
					checksum=0;	
					rxCnt=0;
					iicInfoStruct.rxFinishFlag=1;
						
				}
				_txak=0;				
			}
		}	
	}	
	else  //發生超時
	{
		_simtof=0;
		_simtoen=1;
		//發生超時的時候，需要在主程式重新啟動IIC
	}
	_simf=0;  //清零中斷標誌位
}


void cmdProcess(void)
{
	if(iicInfoStruct.rxFinishFlag)
	{
		iicInfoStruct.rxFinishFlag = 0;
		if(!iicInfoStruct.checkSumErrorFlag)
		{
			if(cmdType.playVoiceCmd)
			{
				DAC_RAMP_UP();
				PLAY_VOICE(voiceInfo.voiceNumH, voiceInfo.voiceNumL, voiceInfo.voiceVolume);
			}
		}
	}
}