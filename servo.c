#include <LPC21xx.H>
#include "led.h"
#include "servo.h"
#include "timer_interrupts.h"

#define DETECOR_bm	(1<<10)

void DetectorInit(){
	IO0DIR &= ~DETECOR_bm;
}

enum DetectorState{
	ACTIVE,
	INACTIVE
};

enum DetectorState eReadDetector(){
	
	int iDetecorCheck;
	iDetecorCheck = IO0PIN;
	
	if((iDetecorCheck & DETECOR_bm) != 0){
		return INACTIVE;
	}
	return ACTIVE;
}


struct Servo sServo;

void Automat(){
			
	switch(sServo.eState){
		
		case SERVO_CALLIB:
		if(eReadDetector() == INACTIVE){
			sServo.eState = SERVO_CALLIB;
			LedStepRight();
		}
		else{
			sServo.eState = IDLE;
			sServo.uiDesiredPosition = 0;
			sServo.uiCurrentPosition = 0;
		}
		break;
		
		
		case OFFSET: 
			if(sServo.uiCurrentPosition == 12){
				sServo.uiCurrentPosition = 0;
				sServo.eState = IDLE;
			}			
			else {
				LedStepRight();
				sServo.uiCurrentPosition++;
				sServo.eState = OFFSET;

}
		case IDLE:
		if(sServo.uiCurrentPosition != sServo.uiDesiredPosition){
			sServo.eState = IN_PROGRESS;
		}
		else{
			sServo.eState = IDLE;
		}
		break;
		
		case IN_PROGRESS:
		if(sServo.uiCurrentPosition > sServo.uiDesiredPosition){
			sServo.eState = IN_PROGRESS;
			LedStepRight();
			sServo.uiCurrentPosition--;
		}
		else if(sServo.uiCurrentPosition < sServo.uiDesiredPosition){
			sServo.eState = IN_PROGRESS;
			LedStepLeft();
			sServo.uiCurrentPosition++;
		}
		else{
			sServo.eState = IDLE;
		}
		break;
	}
}

void ServoInit(unsigned int uiServoFrequency){
	sServo.eState = SERVO_CALLIB;
	DetectorInit();
	LedIint();
	Timer1Interrupts_Init((1000000/uiServoFrequency),&Automat);
}

void ServoCallib(){
	sServo.eState = SERVO_CALLIB;
}

void ServoGoTo(unsigned int uiPosition){
	sServo.uiDesiredPosition = uiPosition;
}

void Servo90(){
    unsigned int nextTarget = sServo.uiDesiredPosition + 12;

    if(nextTarget >= 48){ 
        sServo.uiDesiredPosition = 0;
    } else {
        sServo.uiDesiredPosition = nextTarget;
    }
}
	
