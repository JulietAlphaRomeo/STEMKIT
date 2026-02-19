void BLESerialFnc(){ 

  if (SerialBLE.available()) { // Verifica si hay datos disponibles para leer desde la conexión BLE
    // Lee la cadena de caracteres entrante
    String receiveData = "";
    while (SerialBLE.available()) {
      receiveData += (char)SerialBLE.read();
    }
    
    // Elimina cualquier espacio o salto de línea al final de la cadena
    //receiveData.trim();

    // Imprime la cadena recibida en el monitor serial
    Serial.print("Dato recibido: ");
    Serial.println(receiveData);

    // Opcional: Envía una respuesta de vuelta al dispositivo BLE
    /*
    SerialBLE.print("Mensaje recibido: ");
    SerialBLE.println(receiveData);
    */

    // Lógica de control para el robot con switch case mediante BLE
    char command = receiveData.charAt(0); // Tomamos el primer carácter de la cadena
    switch (command) {
    case 'f':
      adelante(potencia);
      Serial.println("Comando: Adelante");
      break;
    case 'b':
      atras(potencia);
      Serial.println("Comando: Atras");
      break;
    case 'r':
      rotarizq(potencia);
      Serial.println("Comando: Izquierda");
      break;
    case 'l':
      rotarder(potencia);
      Serial.println("Comando: Derecha");
      break;
    case 's':
      detener();
      Serial.println("Comando: Parar");
      break;
    case 'i':
      setServo(0, 0);
      setServo(1, 90);
      delay(500);
      setServo(0, 90);
      setServo(1, 0);
      delay(500);
      Serial.println("Comando: Patear");
      break;
    case '+':
      if ( potencia < 2000 ){
        potencia = potencia + 100;
      }
      Serial.print("Comando: Subir Potencia: ");
      Serial.println(potencia);
      break;
    case '-':
      if ( potencia > 100 ){
        potencia = potencia - 100;
      }
      Serial.print("Comando: Bajar Potencia: ");
      Serial.println(potencia);
      break;
    default:
      // Opcional: acción por defecto si el comando no coincide
      detener();
      Serial.println("Comando no reconocido, deteniendo robot.");
      break;
    }
  }
}