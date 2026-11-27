#include "DHT.h"
//Prototipado ESP32 wokiwi, implementado ESP8266 (ESP-12E)
#if defined(ESP32)

  #define SEG_A 33
  #define SEG_B 25
  #define SEG_C 19
  #define SEG_D 17
  #define SEG_E 5
  #define SEG_F 14
  #define SEG_G 16
  #define SEG_DP 18

  #define RX 3
  #define TX 1
  #define VP 36 

  #define DIGITO_1 26
  #define DIGITO_2 27
  #define PINO_DHT 32
  #define BUT VP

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
  #define SEG_C D1 // GPIO5
  #define SEG_D D3
  #define SEG_E D4
  #define SEG_F D7
  #define SEG_G D2
  #define SEG_DP D0

  #define DIGITO_1 26
  #define DIGITO_2 27
  #define PINO_DHT RX
  #define BUT A0

#else
    #error "Placa nao suportada"
#endif

const int segmentos[8] = {
  SEG_A, SEG_B, SEG_C, SEG_D,
  SEG_E, SEG_F, SEG_G, SEG_DP
};

// Ordem: A, B, C, D, E, F, G, DP
const byte numeros[41][8] = {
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
  {0,0,1,1,1,0,1,0}, // o (25)
  {1,1,1,1,1,0,1,0}, // a (26)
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
int modo = 2;
const int limite = 99;

unsigned long tempo = 0;

DHT dht(PINO_DHT, DHT22);

int temperatura;
int umidade;
int estadoAnterior = HIGH;
unsigned long ultimoClique = 0;
const unsigned long atrasoDebounce = 50;

void setup() {
  // Serial.begin(115200);

  pinMode(DIGITO_1, OUTPUT);
  pinMode(DIGITO_2, OUTPUT);
  // pinMode(BUT, INPUT_PULLUP); analogico nao usa pinmode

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

void loop() {

  int botao_analogico = analogRead(BUT);
  int estadoAtual = (botao_analogico < 500) ? LOW : HIGH;
  if (estadoAnterior != estadoAtual && estadoAtual == HIGH) {
    if (millis() - ultimoClique > 200) {
      modo++;

      if (modo > 3) {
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
  }  
  else if (modo==2) {
  // Incrementa a cada segundo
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
  else if (modo==3) {
    escreve_mensagem(0);
    escreve_mensagem(1);
    escreve_mensagem(2);
    escreve_mensagem(3);

  }  
}

const int mensagens[][10] = {
  {36, 37, 38, 40, 36, 37, 38, 40},
  {0, 23, 10, 16, 17}, //OLA
  {19, 14, 23, 27}, //HELP
  {12, 10, 15, 14, 17, 16, 16}, //CAFE
};

const int quantidade[] = {8, 5, 4, 7};

void escreve_mensagem(int codigo_mensagem) {
  const unsigned long INTERVALO = 1400;

  static int etapa = 0;
  static int mensagem_anterior = -1;
  static unsigned long tempo_anterior = 0;

  int indice = codigo_mensagem - 1;

  if (indice < 0 || indice >= 4) return;

  if (mensagem_anterior != indice) {
    mensagem_anterior = indice;
    etapa = 0;
    tempo_anterior = millis();
  }

  // Atualiza o display continuamente
  mostrar(
    mensagens[indice][etapa],
    mensagens[indice][etapa + 1],
    LOW
  );

  // Avança somente depois de 1400 ms
  if (millis() - tempo_anterior >= INTERVALO) {
    tempo_anterior = millis();

    etapa++;

    if (etapa >= quantidade[indice] - 1) {
      return;
    }
  }
}
