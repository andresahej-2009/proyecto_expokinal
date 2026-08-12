#include <Arduino.h>

#include <esp_now.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

const uint8_t MAC_RIGHT[] = {0xc0, 0xcd, 0xd6, 0xce, 0x61, 0xf8};
const uint8_t MAC_LEFT[] = {0xc0, 0xcd, 0xd6, 0xce, 0x0f, 0x94};
const uint8_t MAC_HUB[] = {0xc0, 0xcd, 0xd6, 0x8d, 0x7b, 0x14};

Adafruit_MPU6050 mpu_l;

#define pulgar_l 33
#define indice_l 32
#define medio_l 35
#define anular_l 34
#define menique_l 39

unsigned long lastMillis = 0;
int valPulgar_l = 0;
int valIndice_l = 0;
int valMedio_l = 0;
int valAnular_l = 0;
int valMenique_l = 0;
int valAx_l = 0;
int valAy_l = 0;
int valAz_l = 0;
int valGx_l = 0;
int valGy_l = 0;
int valGz_l = 0;

struct valSensors_l {
  int pulgar_rcv_l;
  int indice_rcv_l;
  int medio_rcv_l;
  int anular_rcv_l;
  int menique_rcv_l;
  int ax_rcv_l;
  int ay_rcv_l;
  int az_rcv_l;
  int gx_rcv_l;
  int gy_rcv_l;
  int gz_rcv_l;
};
valSensors_l valoresLectura_l;

esp_now_peer_info_t peerInfo;

void setup(void) {
  pinMode(15, OUTPUT);
  pinMode(2, OUTPUT);
  digitalWrite(15, 1);
  digitalWrite(2, 1);

  Serial.begin(115200);
  while (!Serial)
    delay(10); // will pause Zero, Leonardo, etc until serial console opens

  Serial.println("Adafruit MPU6050 test!");

  // Try to initialize!
  if (!mpu_l.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  // Register peer (The Hub)
  memcpy(peerInfo.peer_addr, MAC_HUB, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }


  //setupt motion detection
  mpu_l.setHighPassFilter(MPU6050_HIGHPASS_0_63_HZ);
  mpu_l.setMotionDetectionThreshold(1);
  mpu_l.setMotionDetectionDuration(20);
  mpu_l.setInterruptPinLatch(true);	// Keep it latched.  Will turn off when reinitialized.
  mpu_l.setInterruptPinPolarity(true);
  mpu_l.setMotionInterrupt(true);

  pinMode(pulgar_l, INPUT);
  pinMode(indice_l, INPUT);
  pinMode(medio_l, INPUT);
  pinMode(anular_l, INPUT);
  pinMode(menique_l, INPUT);
}

void loop() {
  if(millis() - lastMillis <= 20){
    return;
  }
  lastMillis = millis();

  sensors_event_t accel_l, gyro_l, temp;
  mpu_l.getEvent(&accel_l, &gyro_l, &temp);

  valPulgar_l = map(analogRead(pulgar_l), 2100, 2900, 0, 100);
  valIndice_l = map(analogRead(indice_l), 2100, 2900, 0, 100);
  valMedio_l = map(analogRead(medio_l), 2100, 2900, 0, 100);
  valAnular_l = map(analogRead(anular_l), 2100, 2900, 0, 100);
  valMenique_l = map(analogRead(menique_l), 2100, 2900, 0, 100);

  valAx_l = accel_l.acceleration.x * 9.806;
  valAy_l = accel_l.acceleration.y * 9.806;
  valAz_l = accel_l.acceleration.z * 9.806;

  valGx_l = gyro_l.gyro.x;
  valGy_l = gyro_l.gyro.y;
  valGz_l = gyro_l.gyro.z;

  valoresLectura_l.pulgar_rcv_l = valPulgar_l;
  valoresLectura_l.indice_rcv_l = valIndice_l;
  valoresLectura_l.medio_rcv_l = valMedio_l;
  valoresLectura_l.anular_rcv_l = valAnular_l;
  valoresLectura_l.menique_rcv_l = valMenique_l;

  valoresLectura_l.ax_rcv_l = valAx_l;
  valoresLectura_l.ay_rcv_l = valAy_l;
  valoresLectura_l.az_rcv_l = valAz_l;

  valoresLectura_l.gx_rcv_l = valGx_l;
  valoresLectura_l.gy_rcv_l = valGy_l;
  valoresLectura_l.gz_rcv_l = valGz_l;

  esp_err_t result = esp_now_send(MAC_HUB, (uint8_t *) &valoresLectura_l, sizeof(valSensors_l));
} 