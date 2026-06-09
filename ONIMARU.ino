#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

// Creamos DOS objetos independientes para cada sensor
Adafruit_MPU6050 mpu1;
Adafruit_MPU6050 mpu2;

// Variables para calcular el tiempo transcurrido (microsegundos)
unsigned long tiempoAnterior1 = 0;
unsigned long tiempoAnterior2 = 0;

// Variables para el Sensor 1 (Mano Izquierda)
float pitch1 = 0, roll1 = 0, yaw1 = 0;
// Variables para el Sensor 2 (Mano Derecha)
float pitch2 = 0, roll2 = 0, yaw2 = 0;

// Variables para guardar los ángulos puros del acelerómetro
float pitchAcel1 = 0;
float rollAcel1 = 0;
float pitchAcel2 = 0;
float rollAcel2 = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(); // Inicializa el bus I2C común

  // Inicializamos el primer MPU (Dirección por defecto 0x68)
  if (!mpu1.begin(0x68)) {
    Serial.println("Error al encontrar el MPU6050 número 1");
    while (1) { delay(10); }
  } 

  // Inicializamos el segundo MPU (Dirección modificada 0x69)
  if (!mpu2.begin(0x69)) {
    Serial.println("Error al encontrar el MPU6050 número 2");
    while (1) { delay(10); }
  }

  mpu1.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu2.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu1.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu2.setGyroRange(MPU6050_RANGE_500_DEG); // <- CORREGIDO: Se añadió el ';' faltante

  // El ancho de banda a 10Hz ayuda mucho a filtrar vibraciones mecánicas
  mpu1.setFilterBandwidth(MPU6050_BAND_10_HZ);
  mpu2.setFilterBandwidth(MPU6050_BAND_10_HZ);

  // Inicializamos los contadores de tiempo en microsegundos
  tiempoAnterior1 = micros();
  tiempoAnterior2 = micros();
}

void loop() {
  // Eventos para almacenar las lecturas de cada uno
  sensors_event_t a1, g1, temp1;
  sensors_event_t a2, g2, temp2;

  // Obtenemos los datos de ambos sensores por separado
  mpu1.getEvent(&a1, &g1, &temp1);
  mpu2.getEvent(&a2, &g2, &temp2);

  // ==========================================
  // --- PROCESAMIENTO SENSOR 1 (Mano Izq) ---
  // ==========================================
  
  // 1. Cálculo del tiempo dt1
  unsigned long tiempoActual1 = micros();
  float dt1 = (tiempoActual1 - tiempoAnterior1) / 1000000.0; 
  tiempoAnterior1 = tiempoActual1;

  // 2. Ángulos del acelerómetro 1
  pitchAcel1 = atan2(-a1.acceleration.x, sqrt(a1.acceleration.y * a1.acceleration.y + a1.acceleration.z * a1.acceleration.z)) * 180.0 / PI;
  rollAcel1  = atan2(a1.acceleration.y, a1.acceleration.z) * 180.0 / PI;

  // 3. Velocidades del giroscopio 1 (Radianes/s a Grados/s)
  float velGiroX1 = g1.gyro.x * 180.0 / PI; 
  float velGiroY1 = g1.gyro.y * 180.0 / PI; 
  float velGiroZ1 = g1.gyro.z * 180.0 / PI; 

  // 4. Filtro Complementario 1
  pitch1 = 0.96 * (pitch1 + velGiroY1 * dt1) + 0.04 * pitchAcel1;
  roll1  = 0.96 * (roll1  + velGiroX1 * dt1) + 0.04 * rollAcel1;
  yaw1  += velGiroZ1 * dt1;


  // ==========================================
  // --- PROCESAMIENTO SENSOR 2 (Mano Der) ---
  // ==========================================
  
  // 1. Cálculo del tiempo dt2
  unsigned long tiempoActual2 = micros();
  float dt2 = (tiempoActual2 - tiempoAnterior2) / 1000000.0; 
  tiempoAnterior2 = tiempoActual2;

  // 2. Ángulos del acelerómetro 2
  pitchAcel2 = atan2(-a2.acceleration.x, sqrt(a2.acceleration.y * a2.acceleration.y + a2.acceleration.z * a2.acceleration.z)) * 180.0 / PI;
  rollAcel2  = atan2(a2.acceleration.y, a2.acceleration.z) * 180.0 / PI;

  // 3. Velocidades del giroscopio 2 (Radianes/s a Grados/s)
  float velGiroX2 = g2.gyro.x * 180.0 / PI; 
  float velGiroY2 = g2.gyro.y * 180.0 / PI; 
  float velGiroZ2 = g2.gyro.z * 180.0 / PI; 

  // 4. Filtro Complementario 2
  pitch2 = 0.96 * (pitch2 + velGiroY2 * dt2) + 0.04 * pitchAcel2;
  roll2  = 0.96 * (roll2  + velGiroX2 * dt2) + 0.04 * rollAcel2;
  yaw2  += velGiroZ2 * dt2;


  // ==========================================
  // --- 4. ENVÍO DE DATOS A PROCESSING -------
  // ==========================================
  // Enviamos los 4 datos en orden estricto, separados por comas
  Serial.print(pitch1); Serial.print(",");
  Serial.print(roll1);  Serial.print(",");
  Serial.print(pitch2); Serial.print(",");
  Serial.print(roll2);  Serial.print(",");
  
  // Enviamos un 0 final para mantener compatibilidad si usabas un 5to dato o Yaw
  Serial.println(0); 

  delay(20); // Tasa de refresco estable de aprox. 50Hz
}