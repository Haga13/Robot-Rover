#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SDA_PIN 21
#define SCL_PIN 22

#define SERVOMIN 450  // Pulse minimum untuk 0 derajat (lebih rendah untuk metal gear)
#define SERVOCENTER 1560
#define SERVOMAX 2720  // Pulse maximum untuk 180 derajat (disesuaikan untuk metal gear)
#define SERVO_FREQ 290

#define SERVO_CHANNEL0 0
#define SERVO_CHANNEL1 1
#define SERVO_CHANNEL2 2
#define SERVO_CHANNEL3 8
#define SERVO_CHANNEL4 9
#define SERVO_CHANNEL5 10

uint8_t masterAddress[] = { 0x00, 0x4b, 0x12, 0xef, 0xa6, 0xa0 };
//00:4b:12:ef:a6:a0 master adddress
typedef struct {
  int angle;
  int mode;
  int value;
} ServoData;
ServoData messageServo;

int pulse(int derajat) {

  derajat = constrain(derajat, 0, 180);

  if (derajat <= 90) {
    return map(derajat, 0, 90, SERVOMIN, SERVOCENTER);
  } else {
    return map(derajat, 0, 180, SERVOCENTER, SERVOMAX);
  }
}

void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *data, int len) {
  memcpy(&messageServo, data, sizeof(messageServo));

  if (messageServo.mode == 1) {
    pwm.setPWM(SERVO_CHANNEL0, 0, pulse(messageServo.angle));
    pwm.setPWM(SERVO_CHANNEL1, 0, pulse(messageServo.angle));
    pwm.setPWM(SERVO_CHANNEL2, 0, pulse(messageServo.angle));
    pwm.setPWM(SERVO_CHANNEL3, 0, pulse(messageServo.angle));
    pwm.setPWM(SERVO_CHANNEL4, 0, pulse(messageServo.angle));
    pwm.setPWM(SERVO_CHANNEL5, 0, pulse(messageServo.angle));
  } 

  if(messageServo.mode == 0){
    pwm.setPWM(SERVO_CHANNEL0, 0, pulse(messageServo.angle));
    pwm.setPWM(SERVO_CHANNEL3, 0, pulse(messageServo.angle));

  }





  // Serial.print("Angle : ");
  // Serial.println(messageServo.angle);
  // Serial.print("Mode : ");
  // Serial.println(messageServo.mode);
  // Serial.print("Value : ");
  // Serial.println(messageServo.value);
}

void setup() {

  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Wire.begin(SDA_PIN, SCL_PIN);
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ);

  // pwm.setPWM(SERVO_CHANNEL0, 0, )
  pwm.setPWM(SERVO_CHANNEL0, 0, pulse(90));
  pwm.setPWM(SERVO_CHANNEL1, 0, pulse(90));
  pwm.setPWM(SERVO_CHANNEL2, 0, pulse(90));
  pwm.setPWM(SERVO_CHANNEL3, 0, pulse(90));
  pwm.setPWM(SERVO_CHANNEL4, 0, pulse(90));
  pwm.setPWM(SERVO_CHANNEL5, 0, pulse(90));


  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
  esp_now_peer_info_t peerInfoMaster = {};
  memcpy(peerInfoMaster.peer_addr, masterAddress, 6);
  peerInfoMaster.channel = 0;
  peerInfoMaster.encrypt = false;

  if (esp_now_add_peer(&peerInfoMaster) != ESP_OK) {
    Serial.println("Failed to add master peer");
    return;
  }
  delay(2000);
  Serial.println("Servo Ready");
}

void loop() {
}
