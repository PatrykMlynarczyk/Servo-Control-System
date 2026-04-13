#include <LPC21xx.H>
#include "timer.h"

#define STOP_bm 0
#define START_bm (1<<0)
#define RESET_bm (1<<1)

#define INTERUPT_bm (1<<0)


void InitTimer0(){
		T0TCR = START_bm;
}


void WaitOnTimer0(unsigned int uiTime){

	T0TCR = RESET_bm;
	while(T0TC < uiTime*15){
		InitTimer0();
	}
	T0TCR = STOP_bm;

}


//------------------------------

void InitTimer0Match0(unsigned int iDelayTime){
	T0MR0 = iDelayTime*15;
	T0MCR |= (INTERUPT_bm | RESET_bm);
	T0TCR |= RESET_bm;
	T0TCR &= ~(RESET_bm);
	InitTimer0();
}

void WaitOnTimer0Match0(){
	while((T0IR & INTERUPT_bm) == 0){
}
	T0IR = INTERUPT_bm;
}
