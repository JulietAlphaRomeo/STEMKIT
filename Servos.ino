#include <Wire.h> // Driver I2C
#include <Adafruit_PWMServoDriver.h> // Libreria para uso de PCA9685

Adafruit_PWMServoDriver servos = Adafruit_PWMServoDriver(0x40); // Declara objeto de libreria para utilizar PCA9685

unsigned int pos0=172; // ancho de pulso en cuentas para posicion 0°
unsigned int pos180=565; // ancho de pulso en cuentas para la posicion 180°

void servosInit(){
  servos.begin(); //Inicializa driver de servos
  servos.setPWMFreq(60); //Frecuecia PWM de 60Hz o T=16,66ms
}

void setServo(uint8_t n_servo, int angulo) {
  int duty;
  duty=map(angulo,0,180,pos0, pos180); // Calcula ciclo de trabajo de salida con base en el angulo requerido
  servos.setPWM(n_servo, 0, duty);   // Establece salida PWM 
}

void servo_barrido(int ai, int af){
    for (int i = ai; i < af; i++){
      setServo(0, i);
      delay(5);
    }
    for (int i = af; i > ai; i--){
      setServo(0, i);
      delay(5);
    }
}

/*////////////////////Ejemplo programa básico de servos
void setup(){
  //Inicialización de servos
  servosInit();
}

void loop(){
  for(int i = 0 ; i < 8 ; i ++)setServo(i, 10);
  delay(2000);
  for(int i = 0 ; i < 8 ; i ++)setServo(i, 170);
  delay(2000);
}
*/

