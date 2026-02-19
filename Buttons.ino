// Obtiene el valor de un boton conectado a expansor1
bool getButtonVal(int button){
  int press = expander1.digitalRead(button);
  if (press == 0){
    delay(100);
    return 0;
  }
  else{
    return 1;
  }
}

//Funcion antirrebote de botón, util para la manipulación de variables
bool antiBounce(int button){
  if(getButtonVal(button) == 0){
    delay(25);
    while(getButtonVal(button == 0));
    return true;
  } else{
    return false;
  }
}