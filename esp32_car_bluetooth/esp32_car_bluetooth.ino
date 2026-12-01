#include <BluetoothSerial.h>

#define PIN1_M1 18
#define PIN2_M1 19

#define PIN1_M2 33
#define PIN2_M2 32

#define PIN1_M3 23
#define PIN2_M3 27

#define PIN1_M4 26
#define PIN2_M4 25


unsigned long ultimoPacchetto = 0;
const unsigned long TIMEOUT = 500; // ms

typedef struct {
  int16_t M1;
  int16_t M2;
  int16_t M3;
  int16_t M4;
} Payload;

Payload datiRicevuti;  // qui vengono salvati i dati in arrivo
BluetoothSerial serialBT;

void setup() {
  Serial.begin(115200);
  serialBT.begin("Esp32-CAR1");
  delay(500);
  
}
void MSG ()
{
  // Riceve lo stesso payload binario usato dal trasmettitore ESP-NOW
  if (serialBT.available() >= (int)sizeof(datiRicevuti)) {
    serialBT.readBytes((uint8_t *)&datiRicevuti, sizeof(datiRicevuti));
    ultimoPacchetto = millis();
  }
}

void scriviMotori(uint8_t pinA, uint8_t pinB, uint8_t val_pinA, uint8_t val_pinB){
  analogWrite(pinA, val_pinA);
  analogWrite(pinB, val_pinB);
}

void loop() {
  MSG();

  if (millis() - ultimoPacchetto > TIMEOUT) {
    // nessun pacchetto da 500ms → ferma i motori
    datiRicevuti.M1 = 0;
    datiRicevuti.M2 = 0;
    datiRicevuti.M3 = 0;
    datiRicevuti.M4 = 0;
    // chiama qui la tua funzione che scrive 0 ai driver motori
  }

  if(datiRicevuti.M1>=0){
    scriviMotori(PIN1_M1, PIN2_M1, abs(datiRicevuti.M1), 0);
  }else{
    scriviMotori(PIN1_M1, PIN2_M1, 0, abs(datiRicevuti.M1));
  }
  if(datiRicevuti.M2<0){
    scriviMotori(PIN1_M2, PIN2_M2, abs(datiRicevuti.M2), 0);
  }else{
    scriviMotori(PIN1_M2, PIN2_M2, 0, abs(datiRicevuti.M2));
  }
  if(datiRicevuti.M3>=0){
    scriviMotori(PIN1_M3, PIN2_M3, abs(datiRicevuti.M3), 0);
  }else{
    scriviMotori(PIN1_M3, PIN2_M3, 0, abs(datiRicevuti.M3));
  }
  if(datiRicevuti.M4<0){
    scriviMotori(PIN1_M4, PIN2_M4, abs(datiRicevuti.M4), 0);
  }else{
    scriviMotori(PIN1_M4, PIN2_M4, 0, abs(datiRicevuti.M4));
  }
  Serial.print(datiRicevuti.M1);Serial.print(" ");Serial.print(datiRicevuti.M2);Serial.print(" ");Serial.print(datiRicevuti.M3);Serial.print(" ");Serial.println(datiRicevuti.M4);
delay(500);
}