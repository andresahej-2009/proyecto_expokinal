#include <Arduino.h>

#include <esp_now.h>
#include <WiFi.h>

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

// =====================================================
// DIRECCIONES MAC
// =====================================================

const uint8_t MAC_RIGHT[] = {0xC0, 0xCD, 0xD6, 0xCE, 0x0F, 0x94};
const uint8_t MAC_LEFT[]  = {0xC0, 0xCD, 0xD6, 0x8D, 0x7B, 0x14};
const uint8_t MAC_HUB[]   = {0x14, 0x33, 0x5C, 0x0C, 0xB5, 0xB4};


// =====================================================
// MPU6050
// =====================================================

Adafruit_MPU6050 mpu_r;


// =====================================================
// PINES DE LOS SENSORES FLEX
// =====================================================

#define pulgar_r  39
#define indice_r  34
#define medio_r   35
#define anular_r  32
#define menique_r 33


// =====================================================
// TIEMPO DE MUESTREO
// =====================================================

unsigned long lastMillis = 0;


// =====================================================
// VALORES DE LOS FLEX
// =====================================================

int valPulgar_r  = 0;
int valIndice_r  = 0;
int valMedio_r   = 0;
int valAnular_r  = 0;
int valMenique_r = 0;


// =====================================================
// VALORES DEL MPU6050
// FLOAT
// =====================================================

float valAx_r = 0.0;
float valAy_r = 0.0;
float valAz_r = 0.0;

float valGx_r = 0.0;
float valGy_r = 0.0;
float valGz_r = 0.0;


// =====================================================
// FILTRO EMA
// =====================================================

float emaPulgar  = 0;
float emaIndice  = 0;
float emaMedio   = 0;
float emaAnular  = 0;
float emaMenique = 0;

const float ALPHA = 0.10;


// =====================================================
// ESTRUCTURA
// =====================================================

struct valSensors_r {

  // FLEX
  int pulgar_rcv_r;
  int indice_rcv_r;
  int medio_rcv_r;
  int anular_rcv_r;
  int menique_rcv_r;

  // ACELERÓMETRO
  float ax_rcv_r;
  float ay_rcv_r;
  float az_rcv_r;

  // GIROSCOPIO
  float gx_rcv_r;
  float gy_rcv_r;
  float gz_rcv_r;
};


valSensors_r valoresLectura_r;

esp_now_peer_info_t peerInfo;


// =====================================================
// FILTRO EMA
// =====================================================

int aplicarEMA(int pin, float &memoriaEMA) {

  int lecturaRaw = analogRead(pin);

  if (memoriaEMA == 0) {
    memoriaEMA = lecturaRaw;
  }

  memoriaEMA =
      (ALPHA * lecturaRaw) +
      ((1.0 - ALPHA) * memoriaEMA);

  return (int)memoriaEMA;
}


// =====================================================
// SETUP
// =====================================================

void setup() {

  pinMode(15, OUTPUT);
  pinMode(2, OUTPUT);

  digitalWrite(15, 1);
  digitalWrite(2, 1);

  Serial.begin(115200);

  while (!Serial) {
    delay(10);
  }

  Serial.println("RIGHT - Iniciando...");


  // ===================================================
  // ADC 12 BITS
  // 0 - 4095
  // ===================================================

  analogReadResolution(12);


  // ===================================================
  // MPU6050
  // ===================================================

  if (!mpu_r.begin()) {

    Serial.println("Failed to find MPU6050 chip");

    while (1) {
      delay(10);
    }
  }

  Serial.println("MPU6050 RIGHT encontrado");


  // ===================================================
  // ESP-NOW
  // ===================================================

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {

    Serial.println("Error initializing ESP-NOW");

    return;
  }


  // ===================================================
  // REGISTRAR HUB
  // ===================================================

  memset(&peerInfo, 0, sizeof(peerInfo));

  memcpy(peerInfo.peer_addr, MAC_HUB, 6);

  peerInfo.channel = 0;
  peerInfo.encrypt = false;


  if (esp_now_add_peer(&peerInfo) != ESP_OK) {

    Serial.println("Failed to add peer");

    return;
  }


  // ===================================================
  // PINES FLEX
  // ===================================================

  pinMode(pulgar_r, INPUT);
  pinMode(indice_r, INPUT);
  pinMode(medio_r, INPUT);
  pinMode(anular_r, INPUT);
  pinMode(menique_r, INPUT);


  Serial.println("RIGHT listo");
}


// =====================================================
// LOOP
// =====================================================

void loop() {

  // Aproximadamente 50 Hz
  if (millis() - lastMillis <= 20) {
    return;
  }

  lastMillis = millis();


  // ===================================================
  // LEER MPU6050
  // ===================================================

  sensors_event_t accel_r;
  sensors_event_t gyro_r;
  sensors_event_t temp;

  mpu_r.getEvent(&accel_r, &gyro_r, &temp);


  // ===================================================
  // LEER FLEX
  // ===================================================

  valPulgar_r  = aplicarEMA(pulgar_r, emaPulgar);
  valIndice_r  = aplicarEMA(indice_r, emaIndice);
  valMedio_r   = aplicarEMA(medio_r, emaMedio);
  valAnular_r  = aplicarEMA(anular_r, emaAnular);
  valMenique_r = aplicarEMA(menique_r, emaMenique);


  // ===================================================
  // MPU6050 COMO FLOAT
  // ===================================================

  valAx_r = accel_r.acceleration.x;
  valAy_r = accel_r.acceleration.y;
  valAz_r = accel_r.acceleration.z;

  valGx_r = gyro_r.gyro.x;
  valGy_r = gyro_r.gyro.y;
  valGz_r = gyro_r.gyro.z;


  // ===================================================
  // EMPAQUETAR
  // ===================================================

  valoresLectura_r.pulgar_rcv_r  = valPulgar_r;
  valoresLectura_r.indice_rcv_r  = valIndice_r;
  valoresLectura_r.medio_rcv_r   = valMedio_r;
  valoresLectura_r.anular_rcv_r  = valAnular_r;
  valoresLectura_r.menique_rcv_r = valMenique_r;

  valoresLectura_r.ax_rcv_r = valAx_r;
  valoresLectura_r.ay_rcv_r = valAy_r;
  valoresLectura_r.az_rcv_r = valAz_r;

  valoresLectura_r.gx_rcv_r = valGx_r;
  valoresLectura_r.gy_rcv_r = valGy_r;
  valoresLectura_r.gz_rcv_r = valGz_r;


  // ===================================================
  // ENVIAR AL HUB
  // ===================================================

  esp_now_send(
    MAC_HUB,
    (uint8_t *)&valoresLectura_r,
    sizeof(valoresLectura_r)
  );
}