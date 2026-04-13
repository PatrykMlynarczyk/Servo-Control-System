enum ServoState{
	SERVO_CALLIB,
	OFFSET,
	IDLE,
	IN_PROGRESS
};
struct Servo {
		enum ServoState eState; 
    unsigned int uiCurrentPosition;
    unsigned int uiDesiredPosition;
};

extern struct Servo sServo; 

void ServoInit(unsigned int uiServoFrequency);
void ServoCallib(void);
void ServoGoTo(unsigned int uiPosition);
void Servo90(void);

