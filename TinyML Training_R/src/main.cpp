#include <Arduino.h>

#include <esp_now.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

const uint8_t MAC_RIGHT[] = {0xc0, 0xcd, 0xd6, 0xce, 0x61, 0xf8};
const uint8_t MAC_LEFT[] = {0xc0, 0xcd, 0xd6, 0xce, 0x0f, 0x94};
const uint8_t MAC_HUB[] = {0xc0, 0xcd, 0xd6, 0x8d, 0x7b, 0x14};

Adafruit_MPU6050 mpu_r;

#define pulgar_r 39
#define indice_r 34
#define medio_r 35
#define anular_r 32
#define menique_r 33

unsigned long lastMillis = 0;
int valPulgar_r = 0;
int valIndice_r = 0;
int valMedio_r = 0;
int valAnular_r = 0;
int valMenique_r = 0;
int valAx_r = 0;
int valAy_r = 0;
int valAz_r = 0;
int valGx_r = 0;
int valGy_r = 0;
int valGz_r = 0;

struct valSensors_r {
  int pulgar_rcv_r;
  int indice_rcv_r;
  int medio_rcv_r;
  int anular_rcv_r;
  int menique_rcv_r;
  int ax_rcv_r;
  int ay_rcv_r;
  int az_rcv_r;
  int gx_rcv_r;
  int gy_rcv_r;
  int gz_rcv_r;
};
valSensors_r valoresLectura_r;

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
  if (!mpu_r.begin()) {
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
  mpu_r.setHighPassFilter(MPU6050_HIGHPASS_0_63_HZ);
  mpu_r.setMotionDetectionThreshold(1);
  mpu_r.setMotionDetectionDuration(20);
  mpu_r.setInterruptPinLatch(true);	// Keep it latched.  Will turn off when reinitialized.
  mpu_r.setInterruptPinPolarity(true);
  mpu_r.setMotionInterrupt(true);

  pinMode(pulgar_r, INPUT);
  pinMode(indice_r, INPUT);
  pinMode(medio_r, INPUT);
  pinMode(anular_r, INPUT);
  pinMode(menique_r, INPUT);
}

void loop() {
  if(millis() - lastMillis <= 20){
    return;
  }
  lastMillis = millis();

  sensors_event_t accel_r, gyro_r, temp;
  mpu_r.getEvent(&accel_r, &gyro_r, &temp);

  valPulgar_r = map(analogRead(pulgar_r), 2100, 2900, 0, 100);
  valIndice_r = map(analogRead(indice_r), 2100, 2900, 0, 100);
  valMedio_r = map(analogRead(medio_r), 2100, 2900, 0, 100);
  valAnular_r = map(analogRead(anular_r), 2100, 2900, 0, 100);
  valMenique_r = map(analogRead(menique_r), 2100, 2900, 0, 100);

  valAx_r = accel_r.acceleration.x * 9.806;
  valAy_r = accel_r.acceleration.y * 9.806;
  valAz_r = accel_r.acceleration.z * 9.806;

  valGx_r = gyro_r.gyro.x;
  valGy_r = gyro_r.gyro.y;
  valGz_r = gyro_r.gyro.z;

  valoresLectura_r.pulgar_rcv_r = valPulgar_r;
  valoresLectura_r.indice_rcv_r = valIndice_r;
  valoresLectura_r.medio_rcv_r = valMedio_r;
  valoresLectura_r.anular_rcv_r = valAnular_r;
  valoresLectura_r.menique_rcv_r = valMenique_r;

  valoresLectura_r.ax_rcv_r = valAx_r;
  valoresLectura_r.ay_rcv_r = valAy_r;
  valoresLectura_r.az_rcv_r = valAz_r;

  valoresLectura_r.gx_rcv_r = valGx_r;
  valoresLectura_r.gy_rcv_r = valGy_r;
  valoresLectura_r.gz_rcv_r = valGz_r;

  esp_err_t result = esp_now_send(MAC_HUB, (uint8_t *) &valoresLectura_r, sizeof(valSensors_r));
}