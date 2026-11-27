// Display 7Segmentos com arduino
// Versão utilizada: Arduino UNO
#include "DHT.h"

#if defined(ESP32)

  #define SEG_A 33
  #define SEG_B 25
  #define SEG_C 19
  #define SEG_D 17
  #define SEG_E 5
  #define SEG_F 14
  #define SEG_G 16
  #define SEG_DP 18

  #define DIGITO_1 26
  #define DIGITO_2 27

#elif defined(ESP8266)

  // ESP8266 ESP-12E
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

  #define SEG_A TX
  #define SEG_B D8
  #define SEG_C D1
  #define SEG_D D3
  #define SEG_E D4
  #define SEG_F D7
  #define SEG_G D2
  #define SEG_DP D0

  #define DIGITO_1 26
  #define DIGITO_2 27

#elif defined(ARDUINO)

  // Arduino Uno / Nano

  #define BUT 13
  #define SEG_A 2
  #define SEG_B 3
  #define SEG_C 11
  #define SEG_D 8 
  #define SEG_E 9
  #define SEG_F 6
  #define SEG_G 7
  #define SEG_DP 10

  #define DIGITO_1 4
  #define DIGITO_2 5
  #define PINO_DHT A1



#else
    #error "Placa nao suportada"
#endif

const int segmentos[8] = {
  SEG_A, SEG_B, SEG_C, SEG_D,
  SEG_E, SEG_F, SEG_G, SEG_DP
};

// Ordem: A, B, C, D, E, F, G, DP
const byte numeros[40][8] = {
  {1,1,1,1,1,1,0,0}, // 0
  {0,1,1,0,0,0,0,0}, // 1
  {1,1,0,1,1,0,1,0}, // 2
  {1,1,1,1,0,0,1,0}, // 3
  {0,1,1,0,0,1,1,0}, // 4
  {1,0,1,1,0,1,1,0}, // 5
  {1,0,1,1,1,1,1,0}, // 6
  {1,1,1,0,0,0,0,0}, // 7
  {1,1,1,1,1,1,1,0}, // 8
  {1,1,1,1,0,1,1,0}, // 9
  {1,1,1,0,0,1,1,0}, // A
  {0,0,1,1,1,1,1,0}, // b
  {1,0,0,1,1,1,0,0}, // C
  {0,1,1,1,1,0,1,0}, // d
  {0,1,1,1,1,0,1,0}, // e
  {1,0,0,0,1,1,1,0}, // F
  {0,0,0,0,0,0,0,1}, // .
  {0,0,0,0,0,0,0,0}, // [ ] vazio
  {0,0,1,0,1,1,1,0}, // h
  {0,1,1,0,1,1,0,0}, // H
  {0,0,0,0,1,0,0,0}, // i
  {0,0,0,0,1,1,0,0}, // |
  {0,1,1,1,1,0,0,0}, // J
  {0,0,0,1,1,1,0,0}, // L
  {0,0,1,0,1,0,1,0}, // n
  {0,0,1,1,1,0,1,0}, // o
  {1,1,0,0,1,1,1,0}, // P
  {0,0,0,1,1,1,1,0}, // t
  {0,1,1,1,1,1,0,0}, // U
  {1,0,0,0,0,0,0,0}, // ~
  {0,0,0,0,0,0,1,0}, // -
  {0,0,0,1,0,0,0,0}, // _
  {1,0,0,1,0,0,0,0}, // =
  {0,0,0,0,0,1,0,0}, // '
  {1,0,0,1,0,0,1,0}, // ≡
  {1,0,0,0,1,1,0,0}, // ↱
  {1,1,1,0,0,0,0,0}, // ↰
  {0,1,1,1,0,0,0,0}, // ↲
  {0,1,1,0,1,1,0,0}, // ⇅
  {1,1,1,0,0,0,0,0}, // ]
};

int numero = 0;
int modo = 0;
const int limite = 99;
int temperatura;
int umidade;
DHT dht(PINO_DHT, DHT22);

unsigned long tempo = 0;

void setup() {
  // Serial.begin(115200);

  pinMode(DIGITO_1, OUTPUT);
  pinMode(DIGITO_2, OUTPUT);
  pinMode(BUT, INPUT_PULLUP);

  for (int i = 0; i < 8; i++) {
    pinMode(segmentos[i], OUTPUT);
  }

  // Desliga os dois dígitos
  digitalWrite(DIGITO_1, HIGH);
  digitalWrite(DIGITO_2, HIGH);

  limpar();
  
  dht.begin();
}

float ler_temperatura() {
  float temp = dht.readTemperature();

  if (isnan(temp) ) {
    return 88;
  }
  return temp;
}

  float ler_umidade() {
    float umid = dht.readHumidity();

    if (isnan(umid)) {
      return 00;
    }

  return umid;
}

void limpar() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(segmentos[i], LOW);
  }
}

void desenhar(int valor) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(segmentos[i], numeros[valor][i]);
  }
}

void mostrar(int dezena, int unidade, int ponto) {

  // Exibe a dezena
  digitalWrite(DIGITO_1, HIGH);
  digitalWrite(DIGITO_2, HIGH);

  limpar();
  desenhar(dezena);

  digitalWrite(DIGITO_1, LOW);
  delay(3);

  

  // Exibe a unidade
  digitalWrite(DIGITO_1, HIGH);
  digitalWrite(DIGITO_2, HIGH);

  limpar();
  desenhar(unidade);

  digitalWrite(DIGITO_2, LOW);  
  digitalWrite(SEG_DP, ponto);
  delay(3);

  // Desliga antes de reiniciar a sequência
  digitalWrite(DIGITO_1, HIGH);
  digitalWrite(DIGITO_2, HIGH);

  
}

  bool estadoAnterior = HIGH;
  unsigned long ultimoClique = 0;

void loop() {

  bool estadoAtual = digitalRead(BUT);

  if (estadoAnterior != estadoAtual && estadoAtual == HIGH) {
    if (millis() - ultimoClique > 200) {
      modo++;

      if (modo > 2) {
        modo = 0;
      }

      ultimoClique = millis();
    }
  }

  estadoAnterior = estadoAtual;

  if (modo==0) {

    //garante que espera pelo menos 2.5 segundos entre cada leitura
    if (millis() - ultimoClique > 2500) {
      temperatura = (int) ler_temperatura();
      mostrar(temperatura / 10, temperatura % 10, HIGH);
    } else {
      mostrar(17, 16, LOW);
    }
  } 
  else if (modo==1) {
    //garante que espera pelo menos 2.5 segundos entre cada leitura
    if (millis() - ultimoClique > 2500) {
      umidade = (int) ler_umidade();
      mostrar(umidade / 10, umidade % 10, LOW);
    
    } else {
      mostrar(16, 17, LOW);
    }
    
  } else {
    // Mostrar contador
    if (millis() - tempo >= 1000) {
      tempo = millis();

      numero++;

      if (numero > limite) {
        numero = 0;
      }

      // Serial.println(numero);
    }

    // Multiplexação contínua
    mostrar(numero / 10, numero % 10, LOW);
  }
}
