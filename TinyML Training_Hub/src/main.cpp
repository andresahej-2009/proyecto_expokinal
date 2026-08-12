#include <Arduino.h>

#include <esp_now.h>
#include <WiFi.h>

const uint8_t MAC_RIGHT[] = {0xc0, 0xcd, 0xd6, 0xce, 0x61, 0xf8};
const uint8_t MAC_LEFT[] = {0xc0, 0xcd, 0xd6, 0xce, 0x0f, 0x94};
const uint8_t MAC_HUB[] = {0xc0, 0xcd, 0xd6, 0x8d, 0x7b, 0x14};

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

void OnDataRecv(const uint8_t * mac_addr, const uint8_t *incomingData, int len);

void setup(){
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  
  esp_now_register_recv_cb(OnDataRecv);
}

void loop(){
  if(millis() - lastMillis <= 20){
    return;
  }
  lastMillis = millis();


  valPulgar_r = valoresLectura_r.pulgar_rcv_r;
  valIndice_r = valoresLectura_r.indice_rcv_r;
  valMedio_r = valoresLectura_r.medio_rcv_r;
  valAnular_r = valoresLectura_r.anular_rcv_r;
  valMenique_r = valoresLectura_r.menique_rcv_r;

  valAx_r = valoresLectura_r.ax_rcv_r;
  valAy_r = valoresLectura_r.ay_rcv_r;
  valAz_r = valoresLectura_r.az_rcv_r;

  valGx_r = valoresLectura_r.gx_rcv_r;
  valGy_r = valoresLectura_r.gy_rcv_r;
  valGz_r = valoresLectura_r.gz_rcv_r;

  valPulgar_l = valoresLectura_l.pulgar_rcv_l;
  valIndice_l = valoresLectura_l.indice_rcv_l;
  valMedio_l = valoresLectura_l.medio_rcv_l;
  valAnular_l = valoresLectura_l.anular_rcv_l;
  valMenique_l = valoresLectura_l.menique_rcv_l;

  valAx_l = valoresLectura_l.ax_rcv_l;
  valAy_l = valoresLectura_l.ay_rcv_l;
  valAz_l = valoresLectura_l.az_rcv_l;

  valGx_l = valoresLectura_l.gx_rcv_l;
  valGy_l = valoresLectura_l.gy_rcv_l;
  valGz_l =valoresLectura_l.gz_rcv_l;


  Serial.print(valPulgar_r); Serial.print(",");
  Serial.print(valIndice_r); Serial.print(",");
  Serial.print(valMedio_r); Serial.print(",");
  Serial.print(valAnular_r); Serial.print(",");
  Serial.print(valMenique_r); Serial.print(",");
  Serial.print(valAx_r); Serial.print(",");
  Serial.print(valAy_r); Serial.print(",");
  Serial.print(valAz_r); Serial.print(",");
  Serial.print(valGx_r); Serial.print(",");
  Serial.print(valGy_r); Serial.print(",");
  Serial.print(valGz_r); Serial.print(",");

  Serial.print(valPulgar_l); Serial.print(",");
  Serial.print(valIndice_l); Serial.print(",");
  Serial.print(valMedio_l); Serial.print(",");
  Serial.print(valAnular_l); Serial.print(",");
  Serial.print(valMenique_l); Serial.print(",");
  Serial.print(valAx_l); Serial.print(",");
  Serial.print(valAy_l); Serial.print(",");
  Serial.print(valAz_l); Serial.print(",");
  Serial.print(valGx_l); Serial.print(",");
  Serial.print(valGy_l); Serial.print(",");
  Serial.println(valGz_l);
}

void OnDataRecv(const uint8_t * mac_addr, const uint8_t *incomingData, int len) {
  // Check if it matches the RIGHT hand MAC address
  if (memcmp(mac_addr, MAC_RIGHT, 6) == 0) {
    memcpy(&valoresLectura_r, incomingData, sizeof(valoresLectura_r));
  } 
  // Check if it matches the LEFT hand MAC address
  else if (memcmp(mac_addr, MAC_LEFT, 6) == 0) {
    memcpy(&valoresLectura_l, incomingData, sizeof(valoresLectura_l));
  }
}