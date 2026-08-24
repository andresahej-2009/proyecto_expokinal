#include <Arduino.h>

#include <esp_now.h>
#include <WiFi.h>


// =====================================================
// DIRECCIONES MAC
// =====================================================

const uint8_t MAC_RIGHT[] = {0xC0, 0xCD, 0xD6, 0xCE, 0x0F, 0x94};
const uint8_t MAC_LEFT[]  = {0xC0, 0xCD, 0xD6, 0x8D, 0x7B, 0x14};
const uint8_t MAC_HUB[]   = {0x14, 0x33, 0x5C, 0x0C, 0xB5, 0xB4};


unsigned long lastMillis = 0;


// =====================================================
// FLEX DERECHO
// =====================================================

int valPulgar_r  = 0;
int valIndice_r  = 0;
int valMedio_r   = 0;
int valAnular_r  = 0;
int valMenique_r = 0;


// =====================================================
// MPU DERECHO
// FLOAT
// =====================================================

float valAx_r = 0.0;
float valAy_r = 0.0;
float valAz_r = 0.0;

float valGx_r = 0.0;
float valGy_r = 0.0;
float valGz_r = 0.0;


// =====================================================
// FLEX IZQUIERDO
// =====================================================

int valPulgar_l  = 0;
int valIndice_l  = 0;
int valMedio_l   = 0;
int valAnular_l  = 0;
int valMenique_l = 0;


// =====================================================
// MPU IZQUIERDO
// FLOAT
// =====================================================

float valAx_l = 0.0;
float valAy_l = 0.0;
float valAz_l = 0.0;

float valGx_l = 0.0;
float valGy_l = 0.0;
float valGz_l = 0.0;


// =====================================================
// ESTRUCTURA MANO DERECHA
// DEBE SER IGUAL A LA DEL EMISOR
// =====================================================

struct valSensors_r {

  int pulgar_rcv_r;
  int indice_rcv_r;
  int medio_rcv_r;
  int anular_rcv_r;
  int menique_rcv_r;

  float ax_rcv_r;
  float ay_rcv_r;
  float az_rcv_r;

  float gx_rcv_r;
  float gy_rcv_r;
  float gz_rcv_r;
};


valSensors_r valoresLectura_r;


// =====================================================
// ESTRUCTURA MANO IZQUIERDA
// DEBE SER IGUAL A LA DEL EMISOR
// =====================================================

struct valSensors_l {

  int pulgar_rcv_l;
  int indice_rcv_l;
  int medio_rcv_l;
  int anular_rcv_l;
  int menique_rcv_l;

  float ax_rcv_l;
  float ay_rcv_l;
  float az_rcv_l;

  float gx_rcv_l;
  float gy_rcv_l;
  float gz_rcv_l;
};


valSensors_l valoresLectura_l;


// =====================================================
// RECEPCIÓN ESP-NOW
// =====================================================

#if defined(ESP_IDF_VERSION_MAJOR) && ESP_IDF_VERSION_MAJOR >= 5

void OnDataRecv(
  const esp_now_recv_info *recv_info,
  const uint8_t *incomingData,
  int len
) {

  const uint8_t *mac_addr = recv_info->src_addr;

#else

void OnDataRecv(
  const uint8_t *mac_addr,
  const uint8_t *incomingData,
  int len
) {

#endif


  // ===================================================
  // MANO DERECHA
  // ===================================================

  if (
    memcmp(mac_addr, MAC_RIGHT, 6) == 0 &&
    len == sizeof(valoresLectura_r)
  ) {

    memcpy(
      &valoresLectura_r,
      incomingData,
      sizeof(valoresLectura_r)
    );
  }


  // ===================================================
  // MANO IZQUIERDA
  // ===================================================

  else if (
    memcmp(mac_addr, MAC_LEFT, 6) == 0 &&
    len == sizeof(valoresLectura_l)
  ) {

    memcpy(
      &valoresLectura_l,
      incomingData,
      sizeof(valoresLectura_l)
    );
  }
}


// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  WiFi.mode(WIFI_STA);

  WiFi.disconnect();


  // ===================================================
  // ESP-NOW
  // ===================================================

  if (esp_now_init() != ESP_OK) {

    Serial.println("Error initializing ESP-NOW");

    return;
  }


  esp_now_register_recv_cb(OnDataRecv);


  Serial.println("HUB listo. Esperando datos...");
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
  // DATOS DERECHA
  // ===================================================

  valPulgar_r  = valoresLectura_r.pulgar_rcv_r;
  valIndice_r  = valoresLectura_r.indice_rcv_r;
  valMedio_r   = valoresLectura_r.medio_rcv_r;
  valAnular_r  = valoresLectura_r.anular_rcv_r;
  valMenique_r = valoresLectura_r.menique_rcv_r;

  valAx_r = valoresLectura_r.ax_rcv_r;
  valAy_r = valoresLectura_r.ay_rcv_r;
  valAz_r = valoresLectura_r.az_rcv_r;

  valGx_r = valoresLectura_r.gx_rcv_r;
  valGy_r = valoresLectura_r.gy_rcv_r;
  valGz_r = valoresLectura_r.gz_rcv_r;


  // ===================================================
  // DATOS IZQUIERDA
  // ===================================================

  valPulgar_l  = valoresLectura_l.pulgar_rcv_l;
  valIndice_l  = valoresLectura_l.indice_rcv_l;
  valMedio_l   = valoresLectura_l.medio_rcv_l;
  valAnular_l  = valoresLectura_l.anular_rcv_l;
  valMenique_l = valoresLectura_l.menique_rcv_l;

  valAx_l = valoresLectura_l.ax_rcv_l;
  valAy_l = valoresLectura_l.ay_rcv_l;
  valAz_l = valoresLectura_l.az_rcv_l;

  valGx_l = valoresLectura_l.gx_rcv_l;
  valGy_l = valoresLectura_l.gy_rcv_l;
  valGz_l = valoresLectura_l.gz_rcv_l;


  // ===================================================
  // ENVIAR 22 VALORES A EDGE IMPULSE
  // ===================================================

  // ---------- MANO DERECHA ----------

  Serial.print(valPulgar_r);
  Serial.print(",");

  Serial.print(valIndice_r);
  Serial.print(",");

  Serial.print(valMedio_r);
  Serial.print(",");

  Serial.print(valAnular_r);
  Serial.print(",");

  Serial.print(valMenique_r);
  Serial.print(",");


  // ---------- MPU DERECHO ----------

  Serial.print(valAx_r, 4);
  Serial.print(",");

  Serial.print(valAy_r, 4);
  Serial.print(",");

  Serial.print(valAz_r, 4);
  Serial.print(",");

  Serial.print(valGx_r, 4);
  Serial.print(",");

  Serial.print(valGy_r, 4);
  Serial.print(",");

  Serial.print(valGz_r, 4);
  Serial.print(",");


  // ---------- MANO IZQUIERDA ----------

  Serial.print(valPulgar_l);
  Serial.print(",");

  Serial.print(valIndice_l);
  Serial.print(",");

  Serial.print(valMedio_l);
  Serial.print(",");

  Serial.print(valAnular_l);
  Serial.print(",");

  Serial.print(valMenique_l);
  Serial.print(",");


  // ---------- MPU IZQUIERDO ----------

  Serial.print(valAx_l, 4);
  Serial.print(",");

  Serial.print(valAy_l, 4);
  Serial.print(",");

  Serial.print(valAz_l, 4);
  Serial.print(",");

  Serial.print(valGx_l, 4);
  Serial.print(",");

  Serial.print(valGy_l, 4);
  Serial.print(",");

  Serial.println(valGz_l, 4);
}