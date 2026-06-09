// Pines
const int pulgar = 33;
const int indice = 32;
const int medio  = 34;
const int menique = 39;

int vPulgar, vIndice, vMedio, vMenique;
int ePulgar, eIndice, eMedio, eMenique;

int margen = 30;

int estado(int v, int a_min, int a_max, int p_min, int p_max, int c_min, int c_max) {
  if (v >= a_min - margen && v <= a_max + margen) return 0; // abierto
  if (v >= p_min - margen && v <= p_max + margen) return 1; // parcial
  if (v >= c_min - margen && v <= c_max + margen) return 2; // cerrado
  return -1;
}

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);
}

void loop() {

  vPulgar = analogRead(pulgar);
  vIndice = analogRead(indice);
  vMedio  = analogRead(medio);
  vMenique = analogRead(menique);

 
   //pulgar
  ePulgar = estado(vPulgar, 2615,2800, 2570,2614, 2380,2569);

  // Índice
  eIndice = estado(vIndice, 2600,2710, 2530,2590, 2300,2520 );

  // Medio
   eMedio  = estado(vMedio, 2570,2700, 2520,2550, 2380,2515);
  // Meñique
   eMenique = estado(vMenique, 2160,2320, 2090,2120, 1900,2080);
  String letra = "";



  if (ePulgar==0 && eIndice==2 && eMedio==2 && eMenique==2) letra="A";
  else if (ePulgar==2 && eIndice==0 && eMedio==0 && eMenique==0) letra="B";
  else if (ePulgar==1 && eIndice==1 && eMedio==2 && eMenique==2) letra="C";
  else if (ePulgar==1 && eIndice==0 && eMedio==2 && eMenique==1) letra="D";
  else if (ePulgar==2 && eIndice==2 && eMedio==2 && eMenique==2) letra="E";
  // F
  else if (ePulgar==2 && eIndice==2 && eMedio==2 && eMenique==2) letra="G";
  else if (ePulgar==2 && eIndice==0 && eMedio==0 && eMenique==2) letra="H";
  else if (ePulgar==2 && eIndice==2 && eMedio==2 && eMenique==0) letra="I";
  else if (ePulgar==2 && eIndice==2 && eMedio==2 && eMenique==0) letra="J";
  else if (ePulgar==2 && eIndice==0 && eMedio==2 && eMenique==2) letra="K";
  else if (ePulgar==0 && eIndice==0 && eMedio==2 && eMenique==2) letra="L";
  else if (ePulgar==0 && eIndice==0 && eMedio==0 && eMenique==2) letra="M";
  else if (ePulgar==2 && eIndice==0 && eMedio==0 && eMenique==2) letra="N";
  else if (ePulgar==1 && eIndice==1 && eMedio==1 && eMenique==1) letra="O";
  else if (ePulgar==2 && eIndice==0 && eMedio==1 && eMenique==2) letra="P";
  // Q 
  else if (ePulgar==2 && eIndice==0 && eMedio==0 && eMenique==2) letra="R";
  else if (ePulgar==2 && eIndice==0 && eMedio==2 && eMenique==2) letra="S";
  else if (ePulgar==2 && eIndice==2 && eMedio==2 && eMenique==0) letra="T";
  else if (ePulgar==2 && eIndice==0 && eMedio==2 && eMenique==0) letra="U";
  else if (ePulgar==2 && eIndice==0 && eMedio==2 && eMenique==2) letra="V";
  else if (ePulgar==2 && eIndice==0 && eMedio==0 && eMenique==2) letra="W";

  // X 
   else if (ePulgar==1 && eIndice==0 && eMedio==0 && eMenique==2) letra="Y";

  // Z
  Serial.print("P:"); Serial.print(vPulgar);
  Serial.print(" I:"); Serial.print(vIndice);
  Serial.print(" M:"); Serial.print(vMedio);
  Serial.print(" Me:"); Serial.print(vMenique);
  Serial.print(" -> ");
  Serial.println(letra);

  delay(200);
}