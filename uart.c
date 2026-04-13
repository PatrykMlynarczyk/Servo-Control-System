#include <LPC210X.H>
#include "uart.h"
#include "string.h"

/************ UART ************/
// U0LCR Line Control Register
#define mDIVISOR_LATCH_ACCES_BIT                   0x00000080
#define m8BIT_UART_WORD_LENGTH                     0x00000003

// UxIER Interrupt Enable Register
#define mRX_DATA_AVALIABLE_INTERRUPT_ENABLE        0x00000001
#define mTHRE_INTERRUPT_ENABLE                     0x00000002

// UxIIR Pending Interrupt Identification Register
#define mINTERRUPT_PENDING_IDETIFICATION_BITFIELD  0x0000000F
#define mTHRE_INTERRUPT_PENDING                    0x00000002
#define mRX_DATA_AVALIABLE_INTERRUPT_PENDING       0x00000004

/************ Interrupts **********/
// VIC (Vector Interrupt Controller) channels
#define VIC_UART0_CHANNEL_NR  6
#define VIC_UART1_CHANNEL_NR  7

// VICVectCntlx Vector Control Registers
#define mIRQ_SLOT_ENABLE                           0x00000020

////////////// Zmienne globalne ////////////
#define NULL '\0'


char cOdebranyZnak;


////////////// RECIEVER /////////////

struct RecieverBuffer Buf;

void Reciever_PutCharacterToBuffer(char cCharacter){
		if(Buf.ucCharCtr >= RECIEVER_SIZE){
			Buf.eStatus = OVERFLOW;
			Buf.ucCharCtr = 0;
		} else if(cCharacter != TERMINATOR){
			Buf.cData[Buf.ucCharCtr] = cCharacter;
		} else {
			Buf.cData[Buf.ucCharCtr] = NULL;
			Buf.eStatus = READY;
			Buf.ucCharCtr = 0;
	}
		if(Buf.eStatus == EMPTY)
			Buf.ucCharCtr++;
}	


enum eRecieverStatus eReciever_GetStatus(void) {
    return Buf.eStatus; 
}

void Reciever_GetStringCopy(char * pcDestination) {
    unsigned char ucByteCtr;
        for (ucByteCtr = 0; Buf.cData[ucByteCtr] != NULL; ucByteCtr++) {
        pcDestination[ucByteCtr] = Buf.cData[ucByteCtr];
    }
    pcDestination[ucByteCtr] = NULL;
    
    Buf.eStatus = EMPTY; 
    Buf.ucCharCtr = 0; 
}

/////////// TRANSMITER ////////////////

struct TransmiterBuffer sTransmiterBuffer;

char Transmiter_GetCharacterFromBuffer(){
	
	if(sTransmiterBuffer.fLastCharacter == 1){
		sTransmiterBuffer.eStatus = FREE;
		sTransmiterBuffer.fLastCharacter = 0;
		return NULL;
	} else if(sTransmiterBuffer.cData[sTransmiterBuffer.cCharCtr] == NULL){
		sTransmiterBuffer.fLastCharacter = 1;
		return TERMINATOR;
	} else {
		sTransmiterBuffer.eStatus = BUSY;
		sTransmiterBuffer.cCharCtr++;
		return sTransmiterBuffer.cData[sTransmiterBuffer.cCharCtr - 1];
	}
}


void Transmiter_SendString(unsigned char cString[]){
  sTransmiterBuffer.eStatus = BUSY;
	CopyString(cString, sTransmiterBuffer.cData);
	U0THR = sTransmiterBuffer.cData[0];
	sTransmiterBuffer.cCharCtr = 1;
}


enum eTransmiterStatus Transmiter_GetStatus(void){
	return sTransmiterBuffer.eStatus;
}


///////////// WATCH /////////


struct Watch MyWatch;

void WatchUpdate(void) {
    MyWatch.ucSeconds++;
    MyWatch.fSecondsValueChanged = 1;

    if (MyWatch.ucSeconds >= 60) {
        MyWatch.ucSeconds = 0;
        MyWatch.ucMinutes++;
        MyWatch.fMinutesValueChanged = 1;
    }
    
    if (MyWatch.ucMinutes >= 60) {
        MyWatch.ucMinutes = 0;
    }
}

///////////////////////////////////////////
__irq void UART0_Interrupt (void) {
   // jesli przerwanie z odbiornika (Rx)
   
   unsigned int uiCopyOfU0IIR=U0IIR; // odczyt U0IIR powoduje jego kasowanie wiec lepiej pracowac na kopii

   if      ((uiCopyOfU0IIR & mINTERRUPT_PENDING_IDETIFICATION_BITFIELD) == mRX_DATA_AVALIABLE_INTERRUPT_PENDING) // odebrano znak
   {
      Reciever_PutCharacterToBuffer(U0RBR);
   } 
   
   if ((uiCopyOfU0IIR & mINTERRUPT_PENDING_IDETIFICATION_BITFIELD) == mTHRE_INTERRUPT_PENDING)              // wyslano znak - nadajnik pusty 
   {
		 unsigned char ucTransmiterBufor = Transmiter_GetCharacterFromBuffer();
		 
     if(ucTransmiterBufor != NULL){
				U0THR=ucTransmiterBufor;
		 }
   }
	
   VICVectAddr = 0; // Acknowledge Interrupt
}

////////////////////////////////////////////
void UART_InitWithInt(unsigned int uiBaudRate){

   // UART0
   PINSEL0 = PINSEL0 | (1<<2)|(1<<0);                           // ustawic pina na odbiornik uart0 i nadajnik 
   U0LCR  |= m8BIT_UART_WORD_LENGTH | mDIVISOR_LATCH_ACCES_BIT; // dlugosc slowa, DLAB = 1
   U0DLL   = ((15000000)/16)/uiBaudRate;                      	// predkosc transmisji
   U0LCR  &= (~mDIVISOR_LATCH_ACCES_BIT);                       // DLAB = 0
   U0IER  |= mRX_DATA_AVALIABLE_INTERRUPT_ENABLE|mTHRE_INTERRUPT_ENABLE;               // ??? co tu robinmy

   // INT
   VICVectAddr2  = (unsigned long) UART0_Interrupt;             // set interrupt service routine address
   VICVectCntl2  = mIRQ_SLOT_ENABLE | VIC_UART0_CHANNEL_NR;     // use it for UART 0 Interrupt
   VICIntEnable |= (0x1 << VIC_UART0_CHANNEL_NR);               // Enable UART 0 Interrupt Channel
}




