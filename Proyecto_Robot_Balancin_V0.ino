///////////Librerias//////////
#include <Wire.h>

#include <IRremote.hpp>
//////////////////CONFIGURACION PINES //////////////////////

const int PIN_IR = 9;

const int LED_R = 10;
const int LED_G = 11;
const int LED_B = 12;


float Kp = 145.0; 
float Ki = 0.25;
float Kd = 1.75;


///////////////////// FUNCION CONTROL REMOTO/////////////////////////
const byte BOTON_PAUSA   = 0x40;
const byte BOTON_DECIMAL = 0x19;

const byte CODIGO_0 = 0x16;
const byte CODIGO_1 = 0x0C;
const byte CODIGO_2 = 0x18;
const byte CODIGO_3 = 0x5E;
const byte CODIGO_4 = 0x8;
const byte CODIGO_5 = 0x1C;
const byte CODIGO_6 = 0x5A;
const byte CODIGO_7 = 0x42;
const byte CODIGO_8 = 0x52;
const byte CODIGO_9 = 0x4A;

String numeroActual = "";
int parametroActual = 0;



void cambiarColor(bool rojo, bool verde, bool azul) {

  digitalWrite(LED_R, rojo);
  digitalWrite(LED_G, verde);
  digitalWrite(LED_B, azul);
}

void ledAzul() {
  cambiarColor(LOW, LOW, HIGH);
}

void ledRojo() {
  cambiarColor(HIGH, LOW, LOW);
}

void ledVerde() {
  cambiarColor(LOW, HIGH, LOW);
}

void ledMorado() {
  cambiarColor(HIGH, LOW, HIGH);
}

void ledAmarillo() {
  cambiarColor(HIGH, HIGH, LOW);
}

void ledApagado() {
  cambiarColor(LOW, LOW, LOW);
}


// =====================================
// PARPADEO AZUL
// =====================================

void parpadearAzul() {

  ledAzul();
  delay(100);

  ledApagado();
  delay(80);

  ledAzul();
}


// =====================================
// IDENTIFICAR DIGITOS
// =====================================

int obtenerDigito(byte comando) {

  switch (comando) {

    case CODIGO_0: return 0;
    case CODIGO_1: return 1;
    case CODIGO_2: return 2;
    case CODIGO_3: return 3;
    case CODIGO_4: return 4;
    case CODIGO_5: return 5;
    case CODIGO_6: return 6;
    case CODIGO_7: return 7;
    case CODIGO_8: return 8;
    case CODIGO_9: return 9;

    default: return -1;
  }
}


void guardarParametro() {

  if (numeroActual.length() == 0 ||
      numeroActual == ".") {

    Serial.println("Ingrese un valor valido");
    return;
  }

  float valor = numeroActual.toFloat();

  switch (parametroActual) {

    case 0:

      Kp = valor;
      ledRojo();

      Serial.print("Kp guardado: ");
      Serial.println(Kp, 4);

      parametroActual++;

      Serial.println("Ingrese Ki:");

      break;


    case 1:

      Ki = valor;
      ledVerde();

      Serial.print("Ki guardado: ");
      Serial.println(Ki, 4);

      parametroActual++;

      Serial.println("Ingrese Kd:");

      break;


    case 2:

      Kd = valor;
      ledMorado();

      Serial.print("Kd guardado: ");
      Serial.println(Kd, 4);

      Serial.println("======================");
      Serial.println("PID CONFIGURADO");

      Serial.print("Kp = ");
      Serial.println(Kp, 4);

      Serial.print("Ki = ");
      Serial.println(Ki, 4);

      Serial.print("Kd = ");
      Serial.println(Kd, 4);

      Serial.println("======================");

      parametroActual = 0;

      Serial.println("Ingrese nuevo Kp:");

      break;
  }

  numeroActual = "";
}


void ingresarDigito(int digito) {

  if (numeroActual.length() >= 10) {

    Serial.println("Limite de digitos alcanzado");
    return;
  }

  numeroActual += String(digito);

  parpadearAzul();

  Serial.print("Valor ingresado: ");
  Serial.println(numeroActual);
}


void ingresarDecimal() {

  if (numeroActual.indexOf('.') == -1) {

    if (numeroActual.length() >= 10) {

      Serial.println("Limite de digitos alcanzado");
      return;
    }

    if (numeroActual.length() == 0) {
      numeroActual = "0";
    }

    numeroActual += ".";

    parpadearAzul();

    Serial.print("Valor ingresado: ");
    Serial.println(numeroActual);
  }
}



//////////////////// VARIABLES MOTORES ////////////////////
const int L_IN1=7;
const int L_IN2 = 8;
const int L_PMW = 3;
const int R_IN1 = 4; 
const int R_IN2 = 5; 
const int R_PMW = 6; 
int valor = 1;
const int velocidad = 150;
const int limite_velocidad = 255; 

//////////////////// VARIABLES PID ////////////////////

float referencia = 1.0; 
float error = 0.0;
float error_anterior = 0.0;
float integral = 0.0;
float salida_PID = 0.0; 

//////////////////// VARIABLES TEMPORALES ////////////////////

const unsigned long PERIODO_US = 5000; 
unsigned long lastTime = 0; 
float dt = 0.0;

//////////////////// VARIABLES DE EMERGENCIA ////////////////////

const float ANGULO_LIMITE = 40.0; 
bool emergencia = false;

//////////////////// FUNCIONES DE EMERGENCIA ////////////////////

void verificarAngulo(float angulo){

  if (abs(angulo)> ANGULO_LIMITE){
    Detener();
    emergencia = true;
  }
}

//////////////////// FUNCIONES MOTORES ////////////////////

void MotorIzquierdo(int velocidad, bool adelante){//Funcion para controlar Motor Izquierdo
  if (adelante) { 
    digitalWrite(L_IN1,HIGH);
    digitalWrite(L_IN2, LOW);
    analogWrite(L_PMW,velocidad);
  }
  else{
    digitalWrite(L_IN1,LOW);
    digitalWrite(L_IN2,HIGH);
    analogWrite(L_PMW,velocidad);
  }
}

void MotorDerecho(int velocidad, bool adelante){//Funcion para controlar Motor Derecho
  if (adelante){
    digitalWrite(R_IN1,HIGH);
    digitalWrite(R_IN2,LOW);
    analogWrite(R_PMW, velocidad);
  }
  else{
    digitalWrite(R_IN1,LOW);
    digitalWrite(R_IN2,HIGH);
    analogWrite(R_PMW, velocidad);
  }
}

void Motores(int velocidad, bool adelante){//Funcion para controlar ambos motores
  if (adelante){
    digitalWrite(R_IN1,HIGH);
    digitalWrite(R_IN2,LOW);
    
    digitalWrite(L_IN1,HIGH);
    digitalWrite(L_IN2, LOW);

    analogWrite(R_PMW, velocidad);
    analogWrite(L_PMW,velocidad);
  }
  else{
    digitalWrite(L_IN1,LOW);
    digitalWrite(L_IN2,HIGH);

    digitalWrite(R_IN1,LOW);
    digitalWrite(R_IN2,HIGH);

    analogWrite(R_PMW, velocidad);
    analogWrite(L_PMW,velocidad);

  }
}

void Detener(){//Funcion para detener los motores
  analogWrite(L_PMW,0);
  analogWrite(R_PMW,0);
}

void pruebaMotores(){//Probamos las funciones
  //Prueba Motor Izquierdo adelante
  MotorIzquierdo(velocidad,true);
  delay(1000);
  Detener();
  delay(100);
  
  MotorIzquierdo(velocidad,false);
  delay(1000);
  Detener();
  delay(100);
  
  MotorDerecho(velocidad,true);
  delay(1000);
  Detener();
  delay(100);

  MotorDerecho(velocidad,false);
  delay(1000);
  Detener();
  delay(100);

  Motores(velocidad,true);
  delay(1000);
  Detener();
  delay(100);

  Motores(velocidad,false);
  delay(1000);
  Detener();
  delay(100);

}

void controlarMotores(float control){

  int velocidad = constrain((int)abs(control), 0, 255); 
  
  if (velocidad == 0){
    Detener();
  }
  else {
    bool adelante = (control < 0);
    Motores(velocidad, adelante);
  }
}

/////FIN FUNCIONES MOTORES///////


/////Sección Módulo MPU6050//////
const int MPU_ADDR = 0x68;

int16_t ax, ay, az;
int16_t gx, gy, gz;

int16_t gx_offset = 0, gy_offset = 0, gz_offset = 0;

float roll = 0, pitch = 0, yaw = 0;

void readMPU6050() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();
  Wire.read(); Wire.read(); // Skip temperature
  gx = Wire.read() << 8 | Wire.read();
  gy = Wire.read() << 8 | Wire.read();
  gz = Wire.read() << 8 | Wire.read();
}

void calibrateGyro() {
  long sumX = 0, sumY = 0, sumZ = 0;
  const int samples = 100;

  for (int i = 0; i < samples; i++) {
    readMPU6050();
    sumX += gx;
    sumY += gy;
    sumZ += gz;
    delay(5);
  }

  gx_offset = sumX / samples;
  gy_offset = sumY / samples;
  gz_offset = sumZ / samples;
}

/////FIN Módulo MPU6050//////

//////////////////// FUNCIÓN PID ////////////////////

float PID(float angulo, float dt){

  // Evitamos divisiones por 0
  if (dt <= 0.0){
    return 0.0;
  }

  //Error de inclinación
  error = referencia - angulo;

  // Término proporcional
  float P = Kp * error;

  // Término integral 
  integral += error * dt;
  integral = constrain(integral, -50.0, 50.0);

  float I = Ki * integral; 

  // Término derivativo 
  float derivada =(error - error_anterior)/dt;
  float D = Kd * derivada; 

  // Señal de control
  salida_PID = P + I + D; 

  //Guardar error anterior
  error_anterior = error; 

  //Limitar salida a rango PWM
  salida_PID = constrain(salida_PID, -255.0, 255.0); 

  return salida_PID;
}

////////////////////  FIN FUNCIÓN PID ////////////////////

//////////////////// FUNCIÓN PARPADEO LED ////////////////////

void verificarFuncionamientoArduino(){

  static unsigned long tiempoAnterior = 0; 

  if (millis() - tiempoAnterior >= 250){

    tiempoAnterior = millis();

    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  }
}

//////////////////// FIN FUNCIÓN PARPADEO LED ////////////////////

void setup() {
  




  //Configuración de Pines
  pinMode(L_IN1,OUTPUT);
  pinMode(L_IN2,OUTPUT);
  pinMode(L_PMW, OUTPUT);

  pinMode(R_IN1,OUTPUT);
  pinMode(R_IN2,OUTPUT);
  pinMode(R_PMW,OUTPUT);

  pinMode(LED_BUILTIN, OUTPUT);
  
  Wire.begin();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); // Power management
  Wire.write(0);
  Wire.endTransmission(true);
  Wire.setWireTimeout(3000, true);
  
  calibrateGyro();
  delay(2000);
  parpadearAzul();

  readMPU6050();

  roll = atan2((float)ay, (float)az) * 180.0 / PI;

  lastTime = micros();

}


void loop() {
  

  // Si se activó la variable emergencia, no se ejecuta el control
  if (emergencia){
    Detener();
    digitalWrite(LED_BUILTIN, HIGH);
    return;
  }

  // Verificamos el funcionamiento del arduino
  verificarFuncionamientoArduino();

  unsigned long now = micros();

  if (now - lastTime >= PERIODO_US){
    dt =(now - lastTime) / 1000000.0;
    lastTime = now; 

    // Leer sensor 
    readMPU6050();

    // Convertir aceleraciones a float
    float ax_f = (float)ax;
    float ay_f = (float)ay;
    float az_f = (float)az;

    // Calcular velocidad de giroo en x
    float gyroX = (gx - gx_offset) / 131.0;

    // Calcular roll
    float roll_acc = atan2(ay_f, az_f) * 180.0 / PI;

    // Filtro complementario
    roll = 0.98 * (roll + gyroX * dt) + 0.02 * roll_acc; 

    // Verificación de inclinación máxima
    verificarAngulo(roll);

    if(emergencia){
      digitalWrite(LED_BUILTIN, HIGH);
      return;
    }

    // Calcular PID utilizado roll   
    float control = PID(roll, dt); 

    // Enviar señal a motores 
    controlarMotores(control);
  }
}

