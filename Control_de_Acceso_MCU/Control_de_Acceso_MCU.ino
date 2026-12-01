#include <MFRC522.h>
#define RST_PIN 9
#define SS_PIN  10


#ifdef MFRC522_SPICLOCK
#undef MFRC522_SPICLOCK
#define MFRC522_SPICLOCK SPI_CLOCK_DIV128
#endif


// CONEXION SERIE
double Baudrate = 9600;
const byte Inicio = 0xA1;
const byte Imprimir = 0xB2;
const byte Confirmacion = 0xC3;

// ENTRADAS Y SALIDAS
const byte pinBoton = 2;
const byte pinCoil = 3;
const byte pinSensor = 4; // -> Sensor de papel
const byte pinBuzzer = 5;
const byte pinPluma = 6;

// CONTROLES DE ACCESO
bool lecturaBoton = LOW;
bool coil = LOW;
bool sensorPapel = LOW;
bool bloquearBoton = false;
byte acceso = 0;

// VARIABLES ANTIREBOTE
bool ultimoEstadoBoton = LOW;
bool ultimaLecturaBoton = LOW;
unsigned long lastDebounceTime;
unsigned long debounceDelay = 100; // 100 para un boton mecanico

// RESET TIMER
unsigned long lastResetTime;
unsigned long resetTimeout = 3333;

// ALARMA DE PAPEL AGOTADO
unsigned long startCount;
unsigned long countTimeout = 5000;

// CONSTANTES RFID
byte sector        = 1;
byte blockAddr     = 4;
byte trailerAddr   = 7;
byte dataBlock[16] = {0x45, 0x4d, 0x50, 0x4c, 0x45, 0x41, 0x44, 0x4f, 0x43, 0x48, 0x41, 0x50, 0x55, 0x52, 0x36, 0x33};
byte cardKey[6] = {0x4a, 0x43, 0x52, 0x50, 0x39, 0x34};

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;


void setup() {
  pinMode(pinBoton, INPUT);
  pinMode(pinCoil, INPUT);
  pinMode(pinSensor, INPUT); 
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinPluma, OUTPUT);
  digitalWrite(pinPluma, HIGH);
  //attachInterrupt(digitalPinToInterrupt(pinBoton), pulsacionBoton, RISING);

  Serial.begin(Baudrate);
  Serial.setTimeout(2000);

  SPI.begin();
  mfrc522.PCD_Init();
  //mfrc522.PCD_SetRegisterBitMask(mfrc522.RFCfgReg, mfrc522.RxGain_48dB);

  for (byte i = 0; i < 6; i++)
  {    
      key.keyByte[i] = cardKey[i];
  }

  lastResetTime = millis();
}


void loop()
{
  // CONEXION ESTABLECIDA
  if (Serial.available()){
    if (Serial.read() == Inicio){
      Alarma();
    }
  }
  
  LecturaBoton();

  // SOLICITUD Y CONFIRMACION DE IMPRESION
  if (bloquearBoton){
    bloquearBoton = false;
    acceso = 3;
    byte datos[1] = {0x00};

    Serial.write(Imprimir);   
    Serial.readBytes(datos, 1);
    if (datos[0] == Imprimir)
    {
      Serial.write(Confirmacion);
      Serial.readBytes(datos, 1);
      if (datos[0] == Confirmacion){
        acceso = 1;
      }    
    }
  }

  // APERTURA DE LA PLUMA
  switch (acceso){
    case 1: // Acceso de cliente
      abrirPluma(true);
      break;
    case 2: // Acceso de empleado
      abrirPluma(false);
      lastResetTime = millis();
      break;
    case 3:
      AccesoNegado();
      break;
    case 4:
      AccesoNegado();
      lastResetTime = millis();
      break;
  }

  ResetTimer();

  LeerRFID();
}


void Alarma(){
  for (byte i = 0; i < 2; i++)
  {
    digitalWrite(pinBuzzer, HIGH);
    delay(100);
    digitalWrite(pinBuzzer, LOW);
    delay(50);
  }
}


void LecturaBoton(){
  // ALGORITMO ANTIREBOTE
  lecturaBoton = digitalRead(pinBoton);
  coil = digitalRead(pinCoil);

  // Si la lectura del boton cambia, ya sea por una pulsacion o por ruido...
  if (lecturaBoton != ultimaLecturaBoton)
  {
    // Se reinicia el temporizador del amortiguador
    lastDebounceTime = millis();
  }

  // Si la lectura del boton ha sido constante el tiempo suficiente, esta se toma como un cambio de estado...
  if ((millis() - lastDebounceTime) > debounceDelay)
  {
    // Y si el estado del boton es distinto al ultimo estado...
    if (lecturaBoton != ultimoEstadoBoton)
    {
      // Este se toma como un cambio de estado...
      ultimoEstadoBoton = lecturaBoton;
      // Y se ejecuta la accion del boton si el estado de activacion coincide
      if (lecturaBoton == LOW)
      {
        if (coil == LOW){
          bloquearBoton = true;
        }
        else{
          acceso = 3;
        }   
      }
    }
  }
  
  // Se toma la lectura del boton para luego compararla con el temporizador del amortiguador
  ultimaLecturaBoton = lecturaBoton;
}


void abrirPluma(bool esCliente){
  acceso = 0;

  digitalWrite(pinBuzzer, HIGH);
  delay(500);
  digitalWrite(pinBuzzer, LOW);
  delay(500);

  if (esCliente == true){
    //Esperar que el ticket se imprima
    startCount = millis();
    do{
      if ((millis() - startCount) > countTimeout){
        Alarma();
        delay(200);
      }
      sensorPapel = digitalRead(pinSensor);
    }
    while(sensorPapel == HIGH);

    // Esperar que el cliente tome el ticket
    do{
      sensorPapel = digitalRead(pinSensor);
    }
    while(sensorPapel == LOW);
  }
    
  digitalWrite(pinPluma, LOW);
  delay(1500);
  digitalWrite(pinPluma, HIGH);

  // Esperar que el coil quede libre
  if (esCliente == true){
    do{
    coil = digitalRead(pinCoil);
    }
    while (coil == LOW);
  }
}


void AccesoNegado(){
  acceso = 0; 
  for (byte i = 0; i < 4; i++)
    {
      digitalWrite(pinBuzzer, HIGH);
      delay(100);
      digitalWrite(pinBuzzer, LOW);
      delay(50);
    }
}


void ResetTimer(){
  if (millis() - lastResetTime > resetTimeout){
    mfrc522.PCD_Init();
    lastResetTime = millis();
  }
}


void LeerRFID(){
  
  if ( ! mfrc522.PICC_IsNewCardPresent()){return;} // Reinicia el ciclo si no hay ninguna tarjeta cerca del lector.
  if ( ! mfrc522.PICC_ReadCardSerial()){return;} // Lee los datos basicos de la tarjeta
  
  if (tryKey(&key)){
    acceso = 2;     
  }  
  else
    acceso = 4;

  // Si la identificaion falla la tarjeta se detiene, por lo que esta se reinicia...
  mfrc522.PICC_IsNewCardPresent();
  mfrc522.PICC_ReadCardSerial();

  // ...y se pone en modo de reposo para evitar lecturas repetivas
  mfrc522.PICC_HaltA(); // Se detiene el PICC
  mfrc522.PCD_StopCrypto1(); // Detiene la encriptacion en el PCD
}


bool tryKey(MFRC522::MIFARE_Key *key)
{ 
  byte buffer[18];
  MFRC522::StatusCode status;
    
  status = (MFRC522::StatusCode) mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, trailerAddr, key, &mfrc522.uid);
  if (status != MFRC522::STATUS_OK) {
      return false;
  }  

  byte byteCount = sizeof(buffer);
  status = mfrc522.MIFARE_Read(blockAddr, buffer, &byteCount);
  if (status != MFRC522::STATUS_OK) {
      return false;
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  for (byte i=0; i < 16; i++){
    if (buffer[i] != dataBlock[i])
    {
      return false;
    }
  }
  return true;
}
