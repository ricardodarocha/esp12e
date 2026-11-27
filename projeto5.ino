// ⠀BUTTERFLY⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⢔⣶⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡼⠗⡿⣾⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡼⠓⡞⢩⣯⡀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣀⠀⠀⠀⠀⠀⠀⠀⠰⡹⠁⢰⠃⣩⣿⡇⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢷⣿⠿⣉⣩⠛⠲⢶⡠⢄⠐⣣⠃⣰⠗⠋⢀⣯⠁⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⣯⣠⠬⠦⢤⣀⠈⠓⢽⣾⢔⣡⡴⠞⠻⠙⢳⡄
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣵⣳⠖⠉⠉⢉⣩⣵⣿⣿⣒⢤⣴⠤⠽⣬⡇
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⢻⣟⠟⠋⢡⡎⢿⢿⠳⡕⢤⡉⡷⡽⠁
// ⣧⢮⢭⠛⢲⣦⣀⠀⠀⠀⠠⡀⠀⠀⠀⡾⣥⣏⣖⡟⠸⢺⠀⠀⠈⠙⠋⠁⠀⠀
// ⠈⠻⣶⡛⠲⣄⠀⠙⠢⣀⠀⢇⠀⠀⠀⠘⠿⣯⣮⢦⠶⠃⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⢻⣿⣥⡬⠽⠶⠤⣌⣣⣼⡔⠊⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⢠⣿⣧⣤⡴⢤⡴⣶⣿⣟⢯⡙⠒⠤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠘⣗⣞⣢⡟⢋⢜⣿⠛⡿⡄⢻⡮⣄⠈⠳⢦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠈⠻⠮⠴⠵⢋⣇⡇⣷⢳⡀⢱⡈⢋⠛⣄⣹⣲⡀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠈⢿⣱⡇⣦⢾⣾⠿⠟⠿⠷⠷⣻⠧⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠻⠽⠞⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀

#include <ESP32Servo.h>

#if defined(ESP32)
  #define D0 0
  #define D1 19
  #define D2 16
  #define D5 14
  #define D6 12
  #define D7 13
  
  #define LED D0
  #define SENSOR_PRESENCA D1
  #define BOTAO_VELOCIDADE D2 // Push button 1 -> ligar entre D2 e GND
  #define BOTAO_PRESENCA D7   // Push button 2 -> ligar entre D7 e GND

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
  
  #define LED D0
  #define SENSOR_PRESENCA D1
  #define BOTAO_VELOCIDADE D2 // Push button 1 -> ligar entre D2 e GND
  #define BOTAO_PRESENCA D7   // Push button 2 -> ligar entre D7 e GND

#elif defined(ARDUINO)
  // Arduino Uno / Nano
  #define D0 0
  #define D1 11
  #define D2 7 
  #define D5 5
  #define D6 6
  #define D7 7
  
  #define LED D0
  #define SENSOR_PRESENCA D1
  #define BOTAO_VELOCIDADE D2 // Push button 1 -> ligar entre D2 e GND
  #define BOTAO_PRESENCA D7   // Push button 2 -> ligar entre D7 e GND

#else
    #error "Placa nao suportada"
#endif

Servo servo1;
Servo servo2;
const int ANGULO = 65;

// Variáveis de controle dos modos
int modoVelocidade = 1; // 1 = Lento, 2 = Médio, 3 = Rápido, 4 = Intermitente
bool presencaManual = false;
bool ultimoEstadoBotaoVel = HIGH;
bool ultimoEstadoBotaoPres = HIGH;

// Variáveis de movimento não-bloqueante (substituem o delay)
int anguloAtual = 0;
int direcao = 1; // 1 = abrindo (0 -> 45), -1 = fechando (45 -> 0)
unsigned long tempoAnteriorServo = 0;
unsigned long tempoPausa = 0;
bool emPausa = false;

void setup() {
  Serial.begin(115200);
  
  pinMode(LED, OUTPUT);
  pinMode(SENSOR_PRESENCA, INPUT_PULLUP); // INPUT quando conectado ao sensor
  pinMode(BOTAO_VELOCIDADE, INPUT_PULLUP);
  pinMode(BOTAO_PRESENCA, INPUT_PULLUP);
  
  servo1.attach(D5); // GPIO 14
  servo2.attach(D6); // GPIO 12
  
  servo1.write(0);
  servo2.write(45);
  digitalWrite(LED, HIGH); // LED apagado (lógica invertida do NodeMCU)
}

void loop() {
  lerBotoes();

  // Ativa se o sensor detectar presença OU se o botão manual estiver ligado
  bool temPresenca = (digitalRead(SENSOR_PRESENCA) == HIGH) || presencaManual;

  if (temPresenca) {
    digitalWrite(LED, LOW); // Acende LED ao detectar presença
    moverAsas();
  } else {
    // Retorna as asas para a posição de repouso se pararem no meio
    if (anguloAtual != 0 || direcao != 1) {
      anguloAtual = 0;
      direcao = 1;
      emPausa = false;
      servo1.write(0);
      servo2.write(45);
    }
    digitalWrite(LED, HIGH); // Apaga LED
  }
}

void lerBotoes() {
  // Botão 1: Alterna velocidade (1 -> 2 -> 3 -> 4 Intermitente)
  bool leituraVel = digitalRead(BOTAO_VELOCIDADE);
  if (leituraVel == LOW && ultimoEstadoBotaoVel == HIGH) {
    delay(50); // Debounce
    modoVelocidade++;
    if (modoVelocidade > 4) {
      modoVelocidade = 1;
    }
    emPausa = false;
    Serial.print("Modo de velocidade: ");
    Serial.println(modoVelocidade);
  }
  ultimoEstadoBotaoVel = leituraVel;

  // Botão 2: Liga/Desliga presença manual
  bool leituraPres = digitalRead(BOTAO_PRESENCA);
  if (leituraPres == LOW && ultimoEstadoBotaoPres == HIGH) {
    delay(50); // Debounce
    presencaManual = !presencaManual;
    Serial.print("Presenca manual: ");
    Serial.println(presencaManual ? "ATIVADA" : "DESATIVADA");
  }
  ultimoEstadoBotaoPres = leituraPres;
}

void moverAsas() {
  unsigned long tempoAtual = millis();
  int intervalo = 20; // Valor base da sua constante VELOCIDADE original

  if (modoVelocidade == 1) {
    intervalo = 35; // Modo 1: Lento e suave
  } else if (modoVelocidade == 2) {
    intervalo = 20; // Modo 2: Médio (sua velocidade original)
  } else if (modoVelocidade == 3) {
    intervalo = 8;  // Modo 3: Rápido (seguro para curso de 45 graus)
  } else if (modoVelocidade == 4) {
    intervalo = 15; // Modo 4: Intermitente (bate e faz pausa de 2 segundos)
    if (emPausa) {
      if (tempoAtual - tempoPausa >= 2000) {
        emPausa = false;
      }
      return;
    }
  }

  if (tempoAtual - tempoAnteriorServo >= intervalo) {
    tempoAnteriorServo = tempoAtual;
    anguloAtual += direcao;

    // Movimento espelhado 
    servo1.write(anguloAtual);
    servo2.write(ANGULO - anguloAtual);

    if (anguloAtual >= ANGULO) {
      direcao = -1; // Começa a fechar
    } else if (anguloAtual <= 0) {
      direcao = 1;  // Começa a abrir
      if (modoVelocidade == 4) {
        emPausa = true; // Pausa de 2s com as asas fechadas no modo intermitente
        tempoPausa = tempoAtual;
      }
    }
  }
}
