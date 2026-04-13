#include <LPC210X.H>
#include "led.h"
#include "keyboard.h"
#include "servo.h"
#include "uart.h"
#include "string.h"
#include "command_decoder.h"
#include "timer_interrupts.h"

char cTekst[16]; 


struct Calculator {
	char cCalcBufor[RECIEVER_SIZE];
	unsigned char CDone;
	unsigned int CValue;
};

struct Calculator sCalc = {"",0,0};

int main(void) {
    UART_InitWithInt(9600);
		ServoInit(50);
    Timer0Interrupts_Init(1000000, &WatchUpdate);
    
    while(1){
		if(eReciever_GetStatus() == READY){
        Reciever_GetStringCopy(sCalc.cCalcBufor);
        DecodeMsg(sCalc.cCalcBufor);
        
        if((ucTokenNr > 0) && (asToken[0].eType == KEYWORD)){
            
            if((asToken[0].uValue.eKeyword) == CALC){
                sCalc.CValue = 2 * asToken[1].uValue.uiValue;
                sCalc.CDone = 1;                    
            }
            
            else if((asToken[0].uValue.eKeyword) == GOTO){
							if(asToken[1].eType == NUMBER)
                ServoGoTo(asToken[1].uValue.uiValue);
            }
            
            else if((asToken[0].uValue.eKeyword) == CALLIB){
                ServoCallib();
            }
        } 
    }
		
		if(Transmiter_GetStatus() == FREE){
			if(sCalc.CDone == 1){
				CopyString("calc ",cTekst);
				AppendUIntToString(sCalc.CValue,cTekst);
				AppendString("\n", cTekst);
				Transmiter_SendString(cTekst);
				sCalc.CDone = 0;
			}
			else if(MyWatch.fMinutesValueChanged == 1){
				CopyString("min ",cTekst);
				AppendUIntToString(MyWatch.ucMinutes,cTekst);
				AppendString("\n", cTekst);
				Transmiter_SendString(cTekst);
				MyWatch.fMinutesValueChanged = 0;
			}
			else if(MyWatch.fSecondsValueChanged == 1){
				CopyString("sec ",cTekst);
				AppendUIntToString(MyWatch.ucSeconds,cTekst);
				AppendString("\n", cTekst);
				Transmiter_SendString(cTekst);
				MyWatch.fSecondsValueChanged = 0;
			}
		}
	}
}
