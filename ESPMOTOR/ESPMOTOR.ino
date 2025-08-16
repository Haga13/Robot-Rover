#include <WiFi.h>
#include <esp_now.h>

uint8_t masterAddress[] = { 0x00, 0x4b, 0x12, 0xee, 0x4d, 0x14 };

typedef struct {
  int mode;  //0-manual, 1-maju otomatis, -1, mundur otomatis
  int value;
  int speed;
  int direction;
} MotorData;

MotorData messageMotor;

#define ENA 25    // Enable pin for motor channel A
#define INA1 26   // Direction pin 1
#define INA2 27   // Direction pin 2
#define PWM_1 14  // PWM pin for speed control (must be PWM capable)

// Motor 2 (Channel B)
#define ENA2 33  // Enable Motor 2
#define INB1 32  // Motor 2 Direction 1
#define INB2 12  // Motor 2 Direction 2
#define PWM_2 13


void stop() {
  digitalWrite(INA1, LOW);  // ← Sebelumnya INA2
  digitalWrite(INA2, LOW);  // ← Sebelumnya INA2dua kali
  analogWrite(PWM_1, 0);

  digitalWrite(INB1, LOW);
  digitalWrite(INB2, LOW);
  analogWrite(PWM_2, 0);
}

void majuOtomatis() {
  digitalWrite(INB2, HIGH);
  digitalWrite(INB1, LOW);
  analogWrite(PWM_2, 150);

  digitalWrite(INA2, HIGH);  // ← Sebelumnya INA2
  digitalWrite(INA1, LOW);   // ← Sebelumnya INA2dua kali
  analogWrite(PWM_1, 150);
} 


void mundurOtomatis() {
  digitalWrite(INB2, LOW);
  digitalWrite(INB1, HIGH);
  analogWrite(PWM_2, 50);

  // Motor 1 Backward - DIPERBAIKI!
  digitalWrite(INA2, LOW);   // ← Sebelumnya INA2
  digitalWrite(INA1, HIGH);  // ← Sebelumnya INA2dua kali
  analogWrite(PWM_1, 50);
}

uint8_t arahMaju(int direction) {
  if (direction == 1) {
    return HIGH;
  } else {
    return LOW;
  }
}
uint8_t arahMundur(int direction) {
  if (direction == -1) {
    return HIGH;
  } else {
    return LOW;
  }
}

void OnDataRecv(const esp_now_recv_info *recv_info, const uint8_t *data, int len) {

  memcpy(&messageMotor, data, sizeof(messageMotor));

  if (messageMotor.mode == 0) {
    digitalWrite(INB2, arahMaju(messageMotor.direction));
    digitalWrite(INB1, arahMundur(messageMotor.direction));
    analogWrite(PWM_1, 200);

    digitalWrite(INA2, arahMaju(messageMotor.direction));
    digitalWrite(INA1, arahMundur(messageMotor.direction));
    analogWrite(PWM_2, 200);
  } else if (messageMotor.mode == 1) {
    majuOtomatis();
  } else {
    mundurOtomatis();
  }

  




  // Serial.print("Mode : ");
  // Serial.println(messageMotor.mode);
  // Serial.print("Value :");
  // Serial.println(messageMotor.value);
  // Serial.print("Speed :");
  // Serial.println(messageMotor.speed);
  // Serial.print("Direction :");
  // Serial.println(messageMotor.direction);
}


void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  pinMode(ENA, OUTPUT);
  pinMode(INA1, OUTPUT);
  pinMode(INA2, OUTPUT);
  pinMode(PWM_1, OUTPUT);
  digitalWrite(ENA, HIGH);  // Enable motor 1
  // Serial.println("Motor 1 Hidup");
  pinMode(ENA2, OUTPUT);
  pinMode(INB1, OUTPUT);
  pinMode(INB2, OUTPUT);
  pinMode(PWM_2, OUTPUT);
  digitalWrite(ENA2, HIGH);  // Enable motor 2
  // Serial.println("Motor 2 Hidup");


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

  Serial.println("Motor Ready");
}


void loop() {
}