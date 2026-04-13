void UART_InitWithInt(unsigned int);
void Reciever_PutCharacterToBuffer(char);
enum eRecieverStatus eReciever_GetStatus(void);
void Reciever_GetStringCopy(char*); 
char Transmiter_GetCharacterFromBuffer(void);
void Transmiter_SendString(unsigned char[]);
enum eTransmiterStatus Transmiter_GetStatus(void);
void WatchUpdate(void);

#define RECIEVER_SIZE 24
#define TRANSMITER_SIZE 24
#define TERMINATOR 0x0D


enum eRecieverStatus {EMPTY, READY, OVERFLOW};

struct RecieverBuffer{ 
	char cData[RECIEVER_SIZE];
	unsigned char ucCharCtr;
	enum eRecieverStatus eStatus;
};

extern struct RecieverBuffer Buf;

enum eTransmiterStatus {FREE, BUSY};

struct TransmiterBuffer{
	char cData[TRANSMITER_SIZE];
	enum eTransmiterStatus eStatus;
	unsigned char fLastCharacter;
	unsigned char cCharCtr;
};

extern struct TransmiterBuffer sTransmiterBuffer;

struct Watch { 
	unsigned char ucMinutes; 
	unsigned char ucSeconds; 
	unsigned char fSecondsValueChanged;
	unsigned char fMinutesValueChanged;
};

extern struct Watch MyWatch;
