#define SOUND_VEL  0.034 //Velocidad del sonido en el aire es de 343m/s, = 0.034 cm/uS

// Funcion para dar pulso a pin TRIGGER del expansor1
void pulseTrig(int trigPin){
  digitalWrite(trigPin, LOW);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
}

// Funcion para obtener distancia (cm) a partir del pulso ECHO del sensor ultrasonico
unsigned long getDistanceCM(int echoPin){
  unsigned long timeMicroseconds = pulseIn(echoPin, HIGH);
  //El tiempo es de ida y vuelta, por lo que tenemos que dividirlo entre 2
  timeMicroseconds = timeMicroseconds/2;
  //v*t = d
  //Multiplicamos velocidad del sonido (cm/Us) por el tiempo del pulso para obtener la distancia.
  unsigned long dist = timeMicroseconds * SOUND_VEL;
  return dist;
}

// Funcion para leer el sensor ultrasónico
void lectura_ultrasonico(){
  pulseTrig(TRIG);
  distCM = getDistanceCM(ECHO);
  Serial.print("Distancia (CM): ");
  Serial.println(distCM);
  delay(100);
}