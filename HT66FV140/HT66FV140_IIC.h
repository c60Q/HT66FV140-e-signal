#ifndef __HT66FV140_IIC_H
#define __HT66FV140_IIC_H

#include "HT66FV140.h"


#define		SDA		_pc2	
#define		SDAC	_pcc2	

#define		SCL		_pc1	
#define		SCLC	_pcc1
	
#define		SDAPU	_pcpu2
#define		SCLPU	_pcpu1

#define		IIC_DeviceAddr	 0x5E	//七位地址：0x5E


/*****************I2C接收命令********************/
#define 	CMD_PLAY_VOICE 		 	 1	//播放音频
#define 	CMD_STOP_PLAY	 		 2	//停止播放
#define 	CMD_VOLUME_SET	 		 3	//音量设置
#define 	CMD_CHECK_PLAY_FINISH	 4	//判断是否播放结束


/*****************I2C发送回复********************/
#define 	IIC_SUCESS				0x00			//指令陈工
#define 	IIC_CSERROR				0xFF			//指令错误
#define		PLAY_STATUS_FINISHED  	0x01, 			// 播放完成
#define		PLAY_STATUS_PLAYING  	0x02,  			// 正在播放


typedef struct
{
	unsigned char rxFinishFlag:1; //接收完成標誌位
	unsigned char checkSumErrorFlag:1;//接收校驗失敗標誌位
	unsigned char rxBuffer[6];//存儲接收數據
	unsigned char txBuffer[15];//存儲發送數據
	
}IIC_INFO;

typedef struct
{
	unsigned char voiceNumH; //語音序號高位字節
	unsigned char voiceNumL;//語音序號低位字節位
	unsigned char voiceVolume;//音頻音量
		
}VOICE_INFO;

typedef struct
{
	unsigned char playVoiceCmd:1;
	unsigned char stopPlayCmd:1;
	unsigned char volumeSetCmd:1;
	unsigned char checkPlayFinishCmd:1;
	
}CMD_TYPE;

void IIC_Slave_Init(void);
void cmdProcess(void);

#endif