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

Adafruit_MPU6050 mpu_l;


// =====================================================
// PINES DE LOS SENSORES FLEX
// =====================================================

#define pulgar_l  33
#define indice_l  32
#define medio_l   35
#define anular_l  34
#define menique_l 39


// =====================================================
// TIEMPO DE MUESTREO
// =====================================================

unsigned long lastMillis = 0;


// =====================================================
// VALORES DE LOS SENSORES FLEX
// =====================================================

int valPulgar_l  = 0;
int valIndice_l  = 0;
int valMedio_l   = 0;
int valAnular_l  = 0;
int valMenique_l = 0;


// =====================================================
// VALORES DEL MPU6050
// =====================================================

float valAx_l = 0.0;
float valAy_l = 0.0;
float valAz_l = 0.0;

float valGx_l = 0.0;
float valGy_l = 0.0;
float valGz_l = 0.0;


// =====================================================
// MEMORIA DEL FILTRO EMA
// =====================================================

float emaPulgar  = 0;
float emaIndice  = 0;
float emaMedio   = 0;
float emaAnular  = 0;
float emaMenique = 0;

const float ALPHA = 0.10;


// =====================================================
// ESTRUCTURA QUE SE ENVÍA AL HUB
// =====================================================

struct valSensors_l {

  // FLEX
  int pulgar_rcv_l;
  int indice_rcv_l;
  int medio_rcv_l;
  int anular_rcv_l;
  int menique_rcv_l;

  // ACELERÓMETRO
  float ax_rcv_l;
  float ay_rcv_l;
  float az_rcv_l;

  // GIROSCOPIO
  float gx_rcv_l;
  float gy_rcv_l;
  float gz_rcv_l;
};


valSensors_l valoresLectura_l;

esp_now_peer_info_t peerInfo;


// =====================================================
// FILTRO EMA PARA LOS FLEX
// =====================================================

int aplicarEMA(int pin, float &memoriaEMA) {

  int lecturaRaw = analogRead(pin);

  // Inicializar el filtro con la primera lectura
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

  Serial.println("LEFT - Iniciando...");


  // ===================================================
  // ADC A 12 BITS
  // RANGO: 0 - 4095
  // ===================================================

  analogReadResolution(12);


  // ===================================================
  // INICIALIZAR MPU6050
  // ===================================================

  Wire.begin(); // Inicialización explícita del bus I2C

  if (!mpu_l.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    // Nota: Removido el while(1) infinito para evitar bloqueo total del nodo
  } else {
    Serial.println("MPU6050 LEFT encontrado");
  }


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

  pinMode(pulgar_l, INPUT);
  pinMode(indice_l, INPUT);
  pinMode(medio_l, INPUT);
  pinMode(anular_l, INPUT);
  pinMode(menique_l, INPUT);


  Serial.println("LEFT listo");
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
  // LEER MPU6050 CON AUTO-RECUPERACIÓN DE BUS
  // ===================================================

  sensors_event_t accel_l;
  sensors_event_t gyro_l;
  sensors_event_t temp;

  bool ok = mpu_l.getEvent(&accel_l, &gyro_l, &temp);

  // Si getEvent falla o los valores son todos 0 (bloqueo de bus)
  if (!ok || (accel_l.acceleration.x == 0.0 && accel_l.acceleration.y == 0.0 && accel_l.acceleration.z == 0.0)) {
    Serial.println("Advertencia: Perdida de I2C con MPU6050 LEFT. Reiniciando bus...");
    
    Wire.end();
    delay(5);
    Wire.begin();
    mpu_l.begin(); // Intenta reconectar dinámicamente con el sensor
  } else {
    valAx_l = accel_l.acceleration.x;
    valAy_l = accel_l.acceleration.y;
    valAz_l = accel_l.acceleration.z;

    valGx_l = gyro_l.gyro.x;
    valGy_l = gyro_l.gyro.y;
    valGz_l = gyro_l.gyro.z;
  }


  // ===================================================
  // LEER FLEX + EMA
  // ===================================================

  valPulgar_l  = aplicarEMA(pulgar_l, emaPulgar);
  valIndice_l  = aplicarEMA(indice_l, emaIndice);
  valMedio_l   = aplicarEMA(medio_l, emaMedio);
  valAnular_l  = aplicarEMA(anular_l, emaAnular);
  valMenique_l = aplicarEMA(menique_l, emaMenique);


  // ===================================================
  // EMPAQUETAR DATOS
  // ===================================================

  valoresLectura_l.pulgar_rcv_l  = valPulgar_l;
  valoresLectura_l.indice_rcv_l  = valIndice_l;
  valoresLectura_l.medio_rcv_l   = valMedio_l;
  valoresLectura_l.anular_rcv_l  = valAnular_l;
  valoresLectura_l.menique_rcv_l = valMenique_l;

  valoresLectura_l.ax_rcv_l = valAx_l;
  valoresLectura_l.ay_rcv_l = valAy_l;
  valoresLectura_l.az_rcv_l = valAz_l;

  valoresLectura_l.gx_rcv_l = valGx_l;
  valoresLectura_l.gy_rcv_l = valGy_l;
  valoresLectura_l.gz_rcv_l = valGz_l;


  // ===================================================
  // ENVIAR AL HUB
  // ===================================================

  esp_now_send(
    MAC_HUB,
    (uint8_t *)&valoresLectura_l,
    sizeof(valoresLectura_l)
  );
}