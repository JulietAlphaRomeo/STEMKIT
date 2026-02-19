#include "PCF8574.h" // Required for PCF8574
#include <BLESerial.h>

// No expander
#define ENA 0
#define SEN0 1
#define SEN1 2
#define SEN2 3
#define SEN3 4
#define ENB 5
#define ECHO 6
#define RGB 7
#define TRIG 10
#define INT_1 20
#define INT_2 21

// Expander 1
#define GO P0
#define RDY P1

#define PAD_CENTER P2
#define PAD_LEFT P4
#define PAD_UP P5
#define PAD_DOWN P6
#define PAD_RIGHT P7

// Expander 2
#define INA1 P1
#define INA2 P0
#define INB1 P3
#define INB2 P2

#define LED0 P4
#define LED1 P5
#define LED2 P6
#define LED3 P7

PCF8574 expander1(0x20);
PCF8574 expander2(0x21);

// Variable sensor ultrasonico
unsigned long distCM = 0;

// Variables sensores infrarrojos
int sens0 = 0; bool s0 = 0;
int sens1 = 0; bool s1 = 0;
int sens2 = 0; bool s2 = 0;
int sens3 = 0; bool s3 = 0;

// Variables de control de programa
int Mode = 0; // Bandera de selección del modo: Manual, Siguelineas, Ultrasonico, BLE
int Menu = 0; // Bandera para el menu del display principal
int flagAuto = 0; // Bandera para seleccionar la dirección del robot en modo automático
int potencia = 1000; // Potencia global de los motores

String device_name = "arisa";
BLESerial SerialBLE;

void setup() {

  // Enlace serial con la computadora
  Serial.begin(115200);

  // Enlance BLE
  SerialBLE.begin(device_name); 

  //Inicialización pantalla SSD1306
  SSD1306Ini(0);

  // Inicialización de botones
  expander1.pinMode(PAD_UP, INPUT_PULLUP);
  expander1.pinMode(PAD_DOWN, INPUT_PULLUP);
  expander1.pinMode(PAD_LEFT, INPUT_PULLUP);
  expander1.pinMode(PAD_RIGHT, INPUT_PULLUP);
  expander1.pinMode(PAD_CENTER, INPUT_PULLUP);

  //Inicialización de pines de control de dirección de motores
  expander2.pinMode(INA1, OUTPUT);
  expander2.pinMode(INA2, OUTPUT);
  expander2.pinMode(INB1, OUTPUT);
  expander2.pinMode(INB2, OUTPUT);

  //Inicialización de pines de control de leds
  expander2.pinMode(LED0, OUTPUT);
  expander2.pinMode(LED1, OUTPUT);
  expander2.pinMode(LED2, OUTPUT);
  expander2.pinMode(LED3, OUTPUT);

  //Inicialización de pines de sensor de ultrasonico
  pinMode(TRIG, OUTPUT); //pin como salida
  pinMode(ECHO, INPUT);  //pin como entrada
  digitalWrite(TRIG, LOW);//Inicializamos el pin con 0

  //Inicialización de expansores
  expander1.begin();
  expander2.begin();

  //Inicialización de servos
  servosInit();

  //Inicialización de ENABLE de Motores
  MotorIni(ENA);
  MotorIni(ENB);

  //Asignación de dirección a motores
  expander2.digitalWrite(INA1, HIGH);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, HIGH);
  expander2.digitalWrite(INB2, LOW);
  MotorPWMWrite(ENA, 0);
  MotorPWMWrite(ENB, 0);

  //Posición Inicial de Servos
  setServo(0, 0);
  setServo(1, 90);
  delay(1000);
  setServo(0, 90);
  setServo(1, 0);
  delay(1000);
}

void loop() {

//Programación de los botones del PAD y del menú principal
  if (getButtonVal(PAD_CENTER) == LOW){
    Serial.print("\tPAD_CENTER: ");
    Serial.println(getButtonVal(PAD_CENTER));
    expander2.digitalWrite(LED0, LOW);
    expander2.digitalWrite(LED1, LOW);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, LOW);
    
    if ((Menu > 0) && (Menu < 6)){ // Selecciona el modo en el menu inicial
      Menu = Menu + 10; // Suma 10 al primer menú para desplegar el segundo menú
      SSD1306Ini(0); // Despliega el segundo menú con la seleccion hecha
    }
    
    else if ((Menu > 10) && (Menu < 16)){ // En el segundo menú regresa al primero
      Menu = 1; // Regresa al menu inicial
      Mode = 0; // Detiene el robot
      SSD1306Ini(0); // Despliega el menú inicial
    }

    if (Menu == 12){ // En el segundo menú entra al modo siguelineas
      Mode = 1;
    }
    else if (Menu == 13){ // En el segundo menú entra al modo ultrasonico
      Mode = 2;
    }
    else if (Menu == 14){ // En el segundo menú entra al modo BLE
      Mode = 3;
    }
    else if (Menu == 15){ // En el segundo menú entra a configurar Potencia
      SSD1306Ini(7); // Despliega potencia
    }
  }

  else if (getButtonVal(PAD_UP) == LOW){
    Serial.print("\tPAD_UP: ");
    Serial.println(getButtonVal(PAD_UP));
    expander2.digitalWrite(LED0, HIGH);
    expander2.digitalWrite(LED1, LOW);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, LOW);
    if ((Menu > 1) && (Menu < 6)){
      Menu = Menu - 1; // Indica el modo en el menu inicial
      SSD1306Ini(0); // Despliega el menú inicial con la seleccion hecha
      delay(200);
    }
    if (Menu == 11){  // En el segundo menú mueve el robot hacia adelante
      adelante(potencia);
      delay(150);
      detener();
    }
    if (Menu == 15){  // Aumenta la potencia en +100
      if ( potencia < 2000 ){ // Limitado por seguridad pero valor máximo de 4000
        potencia = potencia + 100;
      }
      SSD1306Ini(7); // Despliega potencia
      Serial.print("Comando: Sube Potencia: ");
      Serial.println(potencia);
    }
  }

  else if (getButtonVal(PAD_DOWN) == LOW){
    Serial.print("\tPAD_DOWN: ");
    Serial.println(getButtonVal(PAD_RIGHT));
    expander2.digitalWrite(LED0, LOW);
    expander2.digitalWrite(LED1, LOW);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, HIGH);
    if ((Menu > 0) && (Menu < 5)){
      Menu = Menu + 1; // Indica el modo en el menu inicial
      SSD1306Ini(0); // Despliega el menú inicial con la seleccion hecha
      delay(200);
    }
    if (Menu == 11){ // En el segundo menú mueve el robot hacia atrás
      atras(potencia);
      delay(150);
      detener();
    }
    if (Menu == 15){
      if ( potencia > 100 ){
        potencia = potencia - 100;
      }
      SSD1306Ini(7); // Despliega potencia
      Serial.print("Comando: Baja Potencia: ");
      Serial.println(potencia);
    }
  }

  else if (getButtonVal(PAD_LEFT) == LOW){
    Serial.print("\tPAD_LEFT: ");
    Serial.println(getButtonVal(PAD_LEFT));
    expander2.digitalWrite(LED0, LOW);
    expander2.digitalWrite(LED1, LOW);
    expander2.digitalWrite(LED2, HIGH);
    expander2.digitalWrite(LED3, LOW);
    if (Menu == 11){ // En el segundo menú mueve el robot hacia la izquierda
      rotarizq(potencia);
      delay(150);
      detener();
    }
  }

  else if (getButtonVal(PAD_RIGHT) == LOW){
    Serial.print("\tPAD_RIGHT: ");
    Serial.println(getButtonVal(PAD_RIGHT));
    expander2.digitalWrite(LED0, LOW);
    expander2.digitalWrite(LED1, HIGH);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, LOW);
    if (Menu == 11){ // En el segundo menú mueve el robot hacia la derecha
      rotarder(potencia);
      delay(150);
      detener();
    }
  }

/////// Modo siguelineas (línea negra) ///////
  if (Mode == 1){
    potencia = 1000;
    lectura_infrarrojos();
    if (s0 && !s1 && !s2  && s3) { // 2 sensores centrales en linea negra
      adelante(potencia+100);
      delay(150);
      detener();
      flagAuto = 0;
    }
    else if (!s0 && !s1 && !s2  && s3) { // 3 sensores izquierdos en linea negra
      rotarizq(potencia+100);
      delay(50);
      detener();
      flagAuto = 1;
    }  
    else if (!s0 && !s1 && s2  && s3) { // 2 sensores izquierdos en linea negra
      rotarizq(potencia+100);
      delay(100);
      adelante(potencia);
      delay(200);
      detener();
      flagAuto = 2;
    } 
    else if (!s0 && s1 && s2  && s3) {
      rotarizq(potencia);
      delay(150);
      adelante(potencia);
      delay(250);
      detener();
      flagAuto = 3;
    }
    else if (s0 && !s1 && !s2  && !s3) {
      rotarder(potencia);
      delay(50);
      detener();
      flagAuto = -1;
    }  
    else if (s0 && s1 && !s2  && !s3) {
      rotarder(potencia);
      delay(100);
      adelante(potencia);
      delay(200);
      detener();
      flagAuto = -2;
    } 
    else if (s0 && s1 && s2  && !s3) {
      rotarder(potencia);
      delay(150);
      adelante(potencia);
      delay(250);
      detener();
      flagAuto = -3;
    } 
    else if (!s0 && !s1 && !s2  && !s3) { // 4 sensores en linea negra
      if (flagAuto == -1){
        rotarizq(potencia);
        delay(200);
        detener();
        flagAuto = 0;
      }
      else if (flagAuto == 1){
        rotarder(potencia);
        delay(200);
        detener();
        flagAuto = 0;
      }
      else{}
    }
    else if (s0 && s1 && s2  && s3) { // 4 sensores en linea negra
      if (flagAuto == -3){
        rotarizq(potencia);
        delay(250);
        detener();
        flagAuto = 0;
      }
      else if (flagAuto == 3){
        rotarder(potencia);
        delay(250);
        detener();
        flagAuto = 0;
      }
      else {
        detener();
      }
    }
    else {
      if ( (!s0 && s1 && !s2  && !s3) || (!s0 && s1 && s2  && !s3) || (!s0 && !s1 && s2  && !s3) ){
        adelante(potencia+100);
        delay(50);
        detener();
      }
      else{
        detener();
      }
    }
  }

/////// Modo ultrasónico ///////
  if (Mode == 2){
    lectura_ultrasonico();
    if (distCM > 20){
      adelante(potencia*1.5);
      delay(100);
      detener();
    }
    else if (distCM > 10) {
      adelante(potencia);
      delay(150);
      detener();
    }
    else if (distCM > 5) {
      adelante(potencia*0.7);
      delay(100);
      detener();
    }
    else if (distCM > 3) {
      rotarizq(potencia*0.7);
      delay(150);
      detener();
    }
    else if (distCM > 1) {
      atras(potencia);
      delay(100);
      detener();
    }
    else {
      atras(potencia);
      delay(150);
      rotarizq(potencia);
      delay(150);
      detener();
    }
  }

/////// Modo Bluetooth ///////
  if (Mode == 3){
    BLESerialFnc();
  }
}


