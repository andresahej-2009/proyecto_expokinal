#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

// Variables para calcular el tiempo transcurrido (Ahora de forma consistente en microsegundos)
unsigned long tiempoAnterior = 0;

// Variables para los ángulos finales fusionados
float pitch = 0;
float roll = 0;
float yaw = 0;

// Variables para guardar los ángulos puros del acelerómetro
float pitchAcel = 0;
float rollAcel = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!mpu.begin()) {
    while (1) { delay(10); }
  }
  
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  
  // Mantener un ancho de banda bajo (10Hz o 21Hz) ayuda mucho a filtrar vibraciones de alta frecuencia
  mpu.setFilterBandwidth(MPU6050_BAND_10_HZ);

  // CORRECCIÓN: Inicializamos en microsegundos para que coincida con el loop
  tiempoAnterior = micros();
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // --- CÁLCULO DEL TIEMPO EN SEGUNDOS (dt) ---
  unsigned long tiempoActual = micros();
  float dt = (tiempoActual - tiempoAnterior) / 1000000.0; 
  tiempoAnterior = tiempoActual;

  // --- 1. ÁNGULOS DEL ACELERÓMETRO ---
  // CORRECCIÓN DE EJES: 
  // pitchAcel mide la inclinación adelante/atrás (rotación en el eje Y)
  pitchAcel = atan2(-a.acceleration.x, sqrt(a.acceleration.y * a.acceleration.y + a.acceleration.z * a.acceleration.z)) * 180.0 / PI;
  
  // rollAcel mide la inclinación lateral (rotación en el eje X)
  rollAcel = atan2(a.acceleration.y, a.acceleration.z) * 180.0 / PI;

  // --- 2. VELOCIDADES DEL GIROSCOPIO (Conversión de Radianes/s a Grados/s) ---
  float velGiroX = g.gyro.x * 180.0 / PI; // Rotación en X (Roll / Alabeo)
  float velGiroY = g.gyro.y * 180.0 / PI; // Rotación en Y (Pitch / Cabeceo)
  float velGiroZ = g.gyro.z * 180.0 / PI; // Rotación en Z (Yaw / Giro horizontal)

  // --- 3. EL FILTRO COMPLEMENTARIO ---
  // CORRECCIÓN: Asociamos cada velocidad con su respectivo ángulo del acelerómetro
  pitch = 0.96 * (pitch + velGiroY * dt) + 0.04 * pitchAcel; // Eje Y
  roll  = 0.96 * (roll  + velGiroX * dt) + 0.04 * rollAcel;  // Eje X
  
  // El Yaw solo se puede obtener del giroscopio (Sufre de deriva lenta, pero es numéricamente estable)
  yaw += velGiroZ * dt; 

  // --- 4. ENVÍO DE DATOS A PROCESSING ---
  Serial.print(pitch);
  Serial.print(",");
  Serial.print(roll);
  Serial.print(",");
  
  // NOTA: Si deseas activar el movimiento horizontal (Yaw), cambia el '0' por la variable 'yaw'
  Serial.println(0); 

  delay(20); // Mantiene una tasa de refresco estable de aprox. 50Hz
}