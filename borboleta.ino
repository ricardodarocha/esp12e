#include <Servo.h>
#define D0 16
#define D1 5
#define D2 4
#define D3 0
#define D4 2
#define D5 14
#define D6 12
#define D7 13
#define D8 15

#define RX 3
#define TX 1

#define LED D0
#define SENSOR_PRESENCA D1
Servo servo1;
Servo servo2;


const int VELOCIDADE=20;
//desacelera const int VELOCIDADE=2000;
//acelera const int VELOCIDADE=500;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(SENSOR_PRESENCA, INPUT_PULLUP); //INPUT QUANDO CONECTADO
  
  servo1.attach(D5); // GPIO 14
  servo2.attach(D6); // GPIO 12
  
  servo1.write(0);
  servo2.write(45);
  digitalWrite(LED, HIGH);
}

void loop() {

  int movimento = digitalRead(SENSOR_PRESENCA);

  if (movimento == HIGH) {
    digitalWrite(LED, LOW); // Acende LED ao detectar presença

    for (int angulo = 0; angulo <= 45; angulo++) {
      servo1.write(angulo);
      servo2.write(45 - angulo);
      delay(VELOCIDADE);
    }

    delay(2000); 

    for (int angulo = 45; angulo >= 0; angulo--) {
      servo1.write(angulo);
      servo2.write(45 - angulo);
      delay(VELOCIDADE);
    }

    digitalWrite(LED, HIGH); // Apaga LED
  } else {
      delay(5000); 
  }
  
  }
