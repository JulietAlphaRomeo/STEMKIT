// Funcion para calibrar un sensor infrarrojo con los leds
void prueba_infrarrojo(int sensor){
  int sens = analogRead(sensor); // 0 - 1023  (0 para superficies obscuras, 1023 para superficies reflectantes)
  Serial.print("Sensor = ");
  Serial.println(sens);
  if (sens < 850){
    expander2.digitalWrite(LED0, LOW);
    expander2.digitalWrite(LED1, LOW);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, LOW);
  }
  else if (sens < 900){
    expander2.digitalWrite(LED0, HIGH);
    expander2.digitalWrite(LED1, LOW);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, LOW);
  }
  else if (sens < 950){
    expander2.digitalWrite(LED0, HIGH);
    expander2.digitalWrite(LED1, HIGH);
    expander2.digitalWrite(LED2, LOW);
    expander2.digitalWrite(LED3, LOW);
  }
  else if (sens < 1000){
    expander2.digitalWrite(LED0, HIGH);
    expander2.digitalWrite(LED1, HIGH);
    expander2.digitalWrite(LED2, HIGH);
    expander2.digitalWrite(LED3, LOW);
  }
  else {
    expander2.digitalWrite(LED0, HIGH);
    expander2.digitalWrite(LED1, HIGH);
    expander2.digitalWrite(LED2, HIGH);
    expander2.digitalWrite(LED3, HIGH);
  }
}

// Funcion para leer los 4 sensores infrarrojos
void lectura_infrarrojos(){
  sens0 = analogRead(SEN0);
  Serial.print("Sensor0 = ");
  Serial.print(sens0);
  sens1 = analogRead(SEN1);
  Serial.print("\tSensor1 = ");
  Serial.print(sens1);
  sens2 = analogRead(SEN2);
  Serial.print("\tSensor2 = ");
  Serial.print(sens2);
  sens3 = analogRead(SEN3);
  Serial.print("\tSensor3 = ");
  Serial.println(sens3);

  if (sens0 < 3000){ expander2.digitalWrite(LED0, LOW); s0 = 0; }
  else {   expander2.digitalWrite(LED0, HIGH); s0 = 1; }

  if (sens1 < 3600){ expander2.digitalWrite(LED1, LOW); s1 = 0; }
  else { expander2.digitalWrite(LED1, HIGH); s1 = 1; }

  if (sens2 < 3000){ expander2.digitalWrite(LED2, LOW); s2 = 0; }
  else { expander2.digitalWrite(LED2, HIGH); s2 = 1; }

  if (sens3 < 3300){ expander2.digitalWrite(LED3, LOW); s3 = 0; }
  else { expander2.digitalWrite(LED3, HIGH); s3 = 1; }
}