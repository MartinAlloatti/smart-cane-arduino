// Librerías I2C para controlar el Mpu6050
#include "I2Cdev.h"
#include "MPU6050.h"
#include "Wire.h"

MPU6050 sensor;

// Valores RAW (sin procesar) del acelerómetro  en los ejes x,y,z
int ax, ay, az;

//Definimos los pines que vamos a utilizar tanto como sensores y motores
int trigPin = 3;
int echoPin = 2;
int trigPin2 = 4;
int echoPin2 = 5;
int motor = 6;
int motor2 = 7;

void setup() {
  Serial.begin(57600);
  Wire.begin();           //Iniciando I2C  
  sensor.initialize();    //Iniciando el sensor giroscopio
//Salida a monitor serie para comprobar el funcionamiento del giroscopio
  if (sensor.testConnection()) Serial.println("Sensor iniciado correctamente");
  else Serial.println("Error al iniciar el sensor");

//SensoresUltrasonidos
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(motor, OUTPUT);
  pinMode(motor2, OUTPUT);
}

void loop() {
//Sensor ultrasonido A
unsigned int duración, distancia; //Creamos esta variable para saber el tiempo y distancia del sensor A
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
duracion = pulseIn(echoPin, HIGH);  
distancia = duracion / 59; //En esta línea lo que hacemos es dividir por 59 lo que nos da la distancia en Cm

//Sensor ultrasonido B
unsigned int duration2, distancia2; //Creamos esta variable para saber el tiempo y la distancia del sensor B
digitalWrite(trigPin2, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin2, LOW);
duracion2 = pulseIn(echoPin2, HIGH);
distancia2 = duracion2 / 59; //Misma explicacion que la anterior mencionada

//Giroscopio
  sensor.getAcceleration(&ax, &ay, &az);
//Calcular los angulos de inclinacion:
  float anguloX=atan(ax/sqrt(pow(ay,2) + pow(az,2)))*(180.0/3.14);
  float anguloY=atan(ay/sqrt(pow(ax,2) + pow(az,2)))*(180.0/3.14);
//Por defecto inicializo en LOW (motores apagados)
int sMotor = LOW;
int sMotor2 = LOW;

//Si la distancia es menor a 100 Cm activa el motor
if (distancia < 100) sMotor = HIGH;
if (distancia2 > 40) sMotor2 = HIGH;

//Baston recto
if (anguloX >= 50) {
  sMotor = LOW;
  sMotor2 = LOW;
}

//Baston caido
if (anguloX <= 10) {
  sMotor = LOW;
  sMotor2 = LOW;
}

//Mucha distancia en ambos sensores (por seguridad, se podria simplificar)
if (distancia >= 100 and distancia2 <= 40) {
  sMotor = LOW;
  sMotor2 = LOW;
}

//Activa motores
digitalWrite(motor, sMotor);
digitalWrite(motor2, sMotor2);

//Salidas a consola, para obtener informacion sobre el estado de los sensores, giroscopio y motores
//Ultrasonidos
Serial.print("SensorA ");
Serial.print(sMotor);
Serial.print(" - SensorB ");
Serial.print(sMotor2);
Serial.print(" (");
Serial.print(distancia);
Serial.print("cm, ");
Serial.print(distancia2);
Serial.println("cm)");
//Giroscopio
Serial.print("Inclinacion en X: ");
Serial.print(anguloX);
Serial.print("tInclinacion en Y:");
Serial.println(anguloY);
delay(50);}
