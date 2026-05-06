
#include <Wire.h>

// Pines Ultrasonido
const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 13;

// Dirección I2C del MPU6050
const int MPU_ADDR = 0x68; 

// Variables para Acelerómetro
int16_t accelX, accelY, accelZ;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  // Inicializar MPU6050 manualmente
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); // Registro de gestión de energía
  Wire.write(0);    // Despertar al sensor
  if (Wire.endTransmission() != 0) {
    Serial.println("Error: No se pudo despertar al MPU6050. Revisa A4/A5.");
    while(1); 
  }

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  
  Serial.println("--- Sistema Iniciado Correctamente ---");
}

void loop() {
  // 1. LECTURA DEL ULTRASONIDO
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH, 25000);
  int distancia = duracion * 0.034 / 2;

  // 2. LECTURA DEL ACELERÓMETRO (Directa por I2C)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // Empezar a leer desde el registro 0x3B (Accel X)
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true); // Pedir 6 registros (X, Y, Z)

  accelX = Wire.read() << 8 | Wire.read();
  accelY = Wire.read() << 8 | Wire.read();
  accelZ = Wire.read() << 8 | Wire.read();

  // 3. MOSTRAR DATOS
  Serial.print("Dist: ");
  if (distancia == 0) Serial.print("---");
  else Serial.print(distancia);
  Serial.print(" cm | ");

  // Convertimos los valores crudos a algo legible (dividiendo por 16384 para escala 2g)
  Serial.print("X: "); Serial.print(accelX / 16384.0);
  Serial.print(" Y: "); Serial.print(accelY / 16384.0);
  Serial.print(" Z: "); Serial.println(accelZ / 16384.0);

  // 4. LÓGICA DE ALERTA (Pausa de 2 segundos)
  if (distancia > 2 && distancia < 15) {
    digitalWrite(ledPin, HIGH);
    Serial.println(">>> ALERTA: OBJETO CERCA. Pausa de 2 segundos...");
    delay(2000);
    digitalWrite(ledPin, LOW);
    Serial.println("Continuando...");
  } else {
    digitalWrite(ledPin, LOW);
    delay(100); 
  }
}
