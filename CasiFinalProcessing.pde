import processing.serial.*;

Serial miPuerto;
float pitch = 0;
float roll = 0;
float yaw = 0;

// ========================================================
// VARIABLES PARA EL SUAVIZADO (LERP)
// ========================================================
float pitchSuave = 0;
float rollSuave = 0;
float yawSuave = 0;

// Factor de suavizado: 0.1 es un gran equilibrio. 
// Si lo bajas (ej: 0.05) será MÁS SUAVE pero un poco más lento.
// Si lo subes (ej: 0.2) será MÁS RÁPIDO pero transmitirá más vibración.
float factorSuavizado = 0.1;

void setup() {
  // Ampliamos el ancho de la ventana a 1000 para que quepan bien las dos manos
  size(1000, 600, P3D);   
  
  printArray(Serial.list());   
  if (Serial.list().length > 0) {    
    String nombrePuerto = Serial.list()[0]; // Recuerda verificar tu índice [0] o [1] según tu PC 
    miPuerto = new Serial(this, nombrePuerto, 115200);    
    miPuerto.bufferUntil('\n');   
  } else {    
    println("Error: No se encontraron puertos serie.");   
  } 
}

void draw() {   
  background(30);   
  
  // ========================================================   
  // 1. APLICAMOS EL FILTRO DE INTERPOLACIÓN (LERP)   
  // ========================================================   
  pitchSuave = lerp(pitchSuave, pitch, factorSuavizado);   
  rollSuave  = lerp(rollSuave,  roll,  factorSuavizado);   
  yawSuave   = lerp(yawSuave,   yaw,   factorSuavizado);   
  
  // ========================================================   
  // 2. HUD - TEXTOS EN PANTALLA (Plano 2D)   
  // ========================================================   
  fill(255, 200, 0); // Texto color amarillo/naranja   
  textSize(24);      
  text("Pitch: " + nf(pitchSuave, 0, 1) + "°", 30, 40);   
  text("Roll: "  + nf(rollSuave, 0, 1) + "°", 30, 70);   
  text("Yaw: "   + nf(yawSuave, 0, 1) + "°", 30, 100);   
  
  // Activamos la iluminación global para el entorno 3D
  lights();   
  
  // ========================================================   
  // 3. RENDERIZADO DE LA MANO IZQUIERDA (Original)
  // ========================================================   
  pushMatrix();   
    // La posicionamos en el lado izquierdo (30% del ancho de pantalla)
    translate(width * 0.3, height / 2, 0);   
    
    // Aplicamos las rotaciones físicas del sensor MPU6050
    rotateZ(radians(-yawSuave));   
    rotateX(radians(pitchSuave)); 
    rotateX(radians(90));           // Acostamos la mano en el espacio 3D
    rotateY(radians(rollSuave));   
    
    // Llamamos a la función que dibuja la geometría de la mano
    dibujaMano();   
  popMatrix();   
  
  // ========================================================   
  // 4. RENDERIZADO DE LA MANO DERECHA (Efecto Espejo)
  // ========================================================   
  pushMatrix();   
    // La posicionamos en el lado derecho (70% del ancho de pantalla)
    translate(width * 0.7, height / 2, 0);   
    
    // EFECTO ESPEJO: Invierte el eje X local. 
    // Esto reflejará tanto la geometría (el pulgar irá al lado opuesto) 
    // como el sentido de los giros de forma automática.
    scale(-1, 1, 1);   
    
    // Aplicamos EXACTAMENTE las mismas funciones y variables de rotación
    rotateZ(radians(-yawSuave));   
    rotateX(radians(pitchSuave)); 
    rotateX(radians(90));           
    rotateY(radians(rollSuave));   
    
    // Volvemos a llamar a la misma función de dibujo
    dibujaMano();   
  popMatrix();   
}   

// ========================================================
// FUNCIÓN PERSONALIZADA: DISEÑO ANATÓMICO DE LA MANO
// ========================================================
void dibujaMano() {
  fill(220, 180, 140); // Color piel base
  noStroke();   
  
  // 1. Palma   
  pushMatrix();   
    box(100, 100, 30);   
  popMatrix();   
  
  // 2. Dedos (Bucle para generar los 4 dedos principales)   
  int[] longitudesDedos = {80, 95, 85, 65};   
  for (int i = 0; i < 4; i++) {   
    pushMatrix();   
      translate(-35 + (i * 23), -50 - (longitudesDedos[i] / 2), 0);   
      box(20, longitudesDedos[i], 20);   
    popMatrix();   
  }   
  
  // 3. Pulgar (Bloque independiente con su propia rotación)   
  pushMatrix();   
    translate(65, 10, 0);    
    rotateZ(radians(220));    
    box(20, 70, 20);   
  popMatrix();   
}

// ========================================================
// RECEPCIÓN DE DATOS DEL PUERTO SERIE
// ========================================================
void serialEvent(Serial puerto) {   
  String datos = puerto.readStringUntil('\n');      
  if (datos != null) {     
    datos = trim(datos);     
    float[] valores = float(split(datos, ','));            
    
    // Condición de seguridad para evitar que Processing colapse con datos incompletos
    if (valores.length >= 3) {       
      pitch = valores[0];       
      roll = valores[1];       
      yaw = valores[2];             
    }   
  } 
}
