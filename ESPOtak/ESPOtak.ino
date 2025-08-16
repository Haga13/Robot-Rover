#include <WiFi.h>
#include <esp_now.h>

#define PWM_CHANNEL2 13
#define PWM_CHANNEL4 14
#define PWM_CHANNEL5 15
#define PWM_CHANNEL6 16

uint8_t motorAddress[] = {0x00, 0x4b, 0x12, 0xee, 0xbf, 0x28};
uint8_t servoAddress[] = {0x68, 0x25, 0xdd, 0x32, 0xfe, 0xcc};
//68:25:dd:32:fe:cc Servo Address
volatile uint32_t pulseStart2 = 1500;
volatile uint32_t pulseWidth2 = 1500;

volatile uint32_t pulseStart4 = 1500;
volatile uint32_t pulseWidth4 = 1500;

volatile uint32_t pulseStart5 = 1000;
volatile uint32_t pulseWidth5 = 1000;

volatile uint32_t pulseStart6 = 1000;
volatile uint32_t pulseWidth6 = 1000;

// volatile uin

typedef struct {
    int angle;
    int mode;
    int value;
}ServoData;
ServoData messageServo;


typedef struct{
    int mode;
    int value;
    int speed;
    int direction;
}MotorData;
MotorData messageMotor;

void IRAM_ATTR pwm_motor(){
    if(digitalRead(PWM_CHANNEL2) == HIGH){
        pulseStart2 = micros();
    }else{
        pulseWidth2 = micros()- pulseStart2;
    }
}

int kecepatan(int pwmValue){
    if(pwmValue >= 1000 && pwmValue <= 1490){
        return map(pwmValue, 1490, 1000, 0,255);
    }else if(pwmValue >= 1510 && pwmValue <= 2000){
        return map(pwmValue, 1510,2000, 0, 255);
    }else{
        return 0;
    }
}
int arah(int pwmValue){
    if(pwmValue >= 1000 && pwmValue <= 1490){
        return -1;
    }else if(pwmValue >= 1510 && pwmValue <= 2000){
        return 1;
    }else{
        return 0;
    }
}



void IRAM_ATTR pwm_isr() {
    if (digitalRead(PWM_CHANNEL4) == HIGH) {
        pulseStart4 = micros();
    } else {
        pulseWidth4 = micros() - pulseStart4;
    }
}

int derajat(int pulse){
    if(pulse <1000 || pulse>2000){
        return 90;
    }
    return ((pulse - 1000) / 1000.0) * 180;
}

void IRAM_ATTR pwm_mode_motor(){
    if(digitalRead(PWM_CHANNEL5) == HIGH){
        pulseStart5 = micros();
    }else {
        pulseWidth5 = micros() - pulseStart5;
    }
}
int motor_mode(int pwmValue){
    if(pwmValue <= 1100){
        return 0;
    }else if (pwmValue >= 1600){
        return 1;
    }else{
        return -1;
    }
}

void IRAM_ATTR pwm_mode_servo(){
    if(digitalRead(PWM_CHANNEL6) == HIGH){
        pulseStart6 = micros();
    }else{
        pulseWidth6 = micros() - pulseStart6;
    }
}

int servo_mode(int pwmValue){
    if(pwmValue >=1501 && pwmValue <=2000){
        return 1;
    }else{
        return 0;
    }
}

void setup(){
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);
    pinMode(PWM_CHANNEL2, INPUT);
    pinMode(PWM_CHANNEL4, INPUT);
    pinMode(PWM_CHANNEL5, INPUT);
    pinMode(PWM_CHANNEL6, INPUT);

    attachInterrupt(digitalPinToInterrupt(PWM_CHANNEL2), pwm_motor, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PWM_CHANNEL4), pwm_isr, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PWM_CHANNEL5), pwm_mode_motor, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PWM_CHANNEL6), pwm_mode_servo, CHANGE);
    
    if(esp_now_init() !=ESP_OK){
        Serial.println("ESP-NOW init failed");
        return;

    }
    esp_now_peer_info_t peerInfoMotor = {};
    memcpy(peerInfoMotor.peer_addr, motorAddress, 6);
    peerInfoMotor.channel = 0;
    peerInfoMotor.encrypt = false;

    if(esp_now_add_peer(&peerInfoMotor) != ESP_OK){
        Serial.println("Failed to add peer");
        return;
    }

    esp_now_peer_info_t peerInfoServo ={};
    memcpy(peerInfoServo.peer_addr, servoAddress, 6);
    peerInfoServo.channel= 0;
    peerInfoServo.encrypt = false;

    if(esp_now_add_peer(&peerInfoServo) != ESP_OK){
        Serial.println("Failed to add peer");
        return;
    }
    Serial.println("Master Ready");
}

void loop(){
    noInterrupts();
    uint32_t angle = derajat(pulseWidth4);
    uint32_t mode_servo = servo_mode(pulseWidth6);
    uint32_t value_servo = pulseWidth4;

    uint32_t speed = kecepatan(pulseWidth2);
    uint32_t direction = arah(pulseWidth2);
    uint32_t mode_motor = motor_mode(pulseWidth5);
    uint32_t value_motor = pulseWidth2;
    
    
    // uint32_t speed
    interrupts();

    // Serial.print("value");
    // Serial.printlno.value);


    messageServo.angle =  angle ;
    messageServo.mode = mode_servo ;
    messageServo.value = value_servo; 

    messageMotor.speed = speed;
    messageMotor.direction = direction ;
    messageMotor.mode = mode_motor;
    messageMotor.value = value_motor;

    // Serial.println("===============================\n");
    // Serial.print("Servo angle : ");
    // Serial.println(messageServo.angle);
    // Serial.print("Mode Servo : ");
    // Serial.println(messageServo.mode);
    // Serial.print("PWM Value :");
    // Serial.println(messageServo.value);
    // Serial.println("===============================\n");

    // Serial.println("===============================\n");
    // Serial.print("Motor Speed : ");
    // Serial.println(messageMotor.speed);
    // Serial.print("Mode Motor : ");
    // Serial.println(messageMotor.mode);
    // Serial.print("PWM Value :");
    // Serial.println(messageMotor.value);
    // Serial.print("Direction Motor : ");
    // Serial.println(messageMotor.direction);
    // Serial.println("===============================\n");



    esp_now_send(servoAddress,(uint8_t *)&messageServo,sizeof(messageServo));
    esp_now_send(motorAddress,(uint8_t *)&messageMotor,sizeof(messageMotor));

}



