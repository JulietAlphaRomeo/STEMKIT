//Constantes de frecuencia para control de MotoresDC, NO MOVER
#define LEDC_TIMER_12_BIT  12
#define LEDC_BASE_FREQ     50

//Utiliza API ledc para relacionar pin de salida con generador de PWM para motores
void MotorIni(int pin){
  ledcAttach(pin, LEDC_BASE_FREQ, LEDC_TIMER_12_BIT);
}

//Cambia ciclo de trabajo PWM de pin (0 a 4096)
void MotorPWMWrite(int pin, int duty){
  ledcWrite(pin, duty);
}

// Funcion para detener el robot
void detener(){
  SSD1306Ini(0);
  expander2.digitalWrite(INA1, LOW);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, LOW);
  expander2.digitalWrite(INB2, LOW);
  MotorPWMWrite(ENA, 0);
  MotorPWMWrite(ENB, 0);
}

// Funcion para mover robot hacia adelante
void adelante(int velocidad){
  SSD1306Ini(1);
  expander2.digitalWrite(INA1, LOW);
  expander2.digitalWrite(INA2, HIGH);
  expander2.digitalWrite(INB1, HIGH);
  expander2.digitalWrite(INB2, LOW);
  MotorPWMWrite(ENA, velocidad);
  MotorPWMWrite(ENB, velocidad);
}

// Funcion para mover robot hacia atrás
void atras(int velocidad){
  SSD1306Ini(2);
  expander2.digitalWrite(INA1, HIGH);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, LOW);
  expander2.digitalWrite(INB2, HIGH);
  MotorPWMWrite(ENA, velocidad);
  MotorPWMWrite(ENB, velocidad);
}

// Funcion para rotar el motor a la izquierda
void rotarizq(int velocidad){
  SSD1306Ini(3);
  expander2.digitalWrite(INA1, HIGH);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, HIGH);
  expander2.digitalWrite(INB2, LOW);
  MotorPWMWrite(ENA, velocidad);
  MotorPWMWrite(ENB, velocidad);
}

// Funcion para mover robot hacia la derecha
void rotarder(int velocidad){
  SSD1306Ini(4);
  expander2.digitalWrite(INA1, LOW);
  expander2.digitalWrite(INA2, HIGH);
  expander2.digitalWrite(INB1, LOW);
  expander2.digitalWrite(INB2, HIGH);
  MotorPWMWrite(ENA, velocidad);
  MotorPWMWrite(ENB, velocidad);
}

// Funcion para pivotar el robot a la izquierda
void pivotizq(int velocidad){
  SSD1306Ini(5);
  expander2.digitalWrite(INA1, HIGH);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, LOW);
  expander2.digitalWrite(INB2, LOW);
  MotorPWMWrite(ENA, velocidad);
  MotorPWMWrite(ENB, 0);
}

// Funcion para pivotar el robot a la derecha
void pivotder(int velocidad){
  SSD1306Ini(6);
  expander2.digitalWrite(INA1, LOW);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, LOW);
  expander2.digitalWrite(INB2, HIGH);
  MotorPWMWrite(ENA, 0);
  MotorPWMWrite(ENB, velocidad);
}

// Funcion para rotar el motor a la izquierda
void rotarizqT(int velocidadB, int velocidadA){
  SSD1306Ini(7);
  expander2.digitalWrite(INA1, HIGH);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, HIGH);
  expander2.digitalWrite(INB2, LOW);
  MotorPWMWrite(ENA, velocidadA);
  MotorPWMWrite(ENB, velocidadB);
}

// Funcion para mover robot hacia la derecha
void rotarderT(int velocidadB, int velocidadA){
  SSD1306Ini(8);
  expander2.digitalWrite(INA1, LOW);
  expander2.digitalWrite(INA2, HIGH);
  expander2.digitalWrite(INB1, LOW);
  expander2.digitalWrite(INB2, HIGH);
  MotorPWMWrite(ENA, velocidadA);
  MotorPWMWrite(ENB, velocidadB);
}

/*////////////////////Ejemplo programa básico de motores
void setup(){
  //Inicialización de pines de control de dirección de motores
  expander2.pinMode(INA1, OUTPUT);
  expander2.pinMode(INA2, OUTPUT);
  expander2.pinMode(INB1, OUTPUT);
  expander2.pinMode(INB2, OUTPUT);

  //Inicialización de expansores
  expander2.begin();

  //Inicialización de ENABLE de Motores
  MotorIni(ENA);
  MotorIni(ENB);

  //Asignación de dirección a motores
  expander2.digitalWrite(INA1, HIGH);
  expander2.digitalWrite(INA2, LOW);
  expander2.digitalWrite(INB1, HIGH);
  expander2.digitalWrite(INB2, LOW);

  MotorPWMWrite(ENA, 4096);
  MotorPWMWrite(ENB, 4096);
}

void loop(){

}
*/