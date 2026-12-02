// Biblioteca para display MAX7219
#include <LedControl.h>

// DIN, CLK, CS, quantidade de displays
LedControl lc = LedControl(11, 13, 10, 1);


// ===== CONFIGURAÇÕES DO JOGO =====

const int TOTAL_FASES = 9;

const int SEQUENCIA_INICIAL = 1;

const int TEMPO_SIMBOLO = 700;
const int TEMPO_PAUSA = 250;

const int ROTACAO = 1;

// Tempo do pisca-pisca na tela de espera
const int TEMPO_ESPERA_LIGADO = 600;
const int TEMPO_ESPERA_DESLIGADO = 300;

// Pontuação
const int PONTOS_POR_FASE = 100;
const int PONTUACAO_VITORIA = 900;

int pontos = 0;


// ===== BOTÕES =====

const int pinos[3] = {2, 3, 4};

const char* nomes[3] = {
  "Quadrado",
  "X",
  "Circulo"
};


// ===== DESENHOS =====

byte quadrado[8] = {
  B11111111, B10000001, B10000001, B10000001,
  B10000001, B10000001, B10000001, B11111111
};

byte xis[8] = {
  B10000001, B01000010, B00100100, B00011000,
  B00011000, B00100100, B01000010, B10000001
};

byte circulo[8] = {
  B00111100, B01000010, B10000001, B10000001,
  B10000001, B10000001, B01000010, B00111100
};

byte feliz[8] = {
  B00111100, B01000010, B10100101, B10000001,
  B10100101, B10011001, B01000010, B00111100
};

byte triste[8] = {
  B00111100, B01000010, B10100101, B10000001,
  B10011001, B10100101, B01000010, B00111100
};

// Símbolo de "play" (triângulo apontando para a direita)
byte iniciar[8] = {
  B11000000, B11110000, B11111100, B11111111,
  B11111111, B11111100, B11110000, B11000000
};

byte numeros[9][8] = {

  // 1
  {
    B00011000, B00111000, B00011000, B00011000,
    B00011000, B00011000, B00111100, B00000000
  },

  // 2
  {
    B00111100, B01100110, B00000110, B00001100,
    B00110000, B01100000, B01111110, B00000000
  },

  // 3
  {
    B00111100, B01100110, B00000110, B00011100,
    B00000110, B01100110, B00111100, B00000000
  },

  // 4
  {
    B00001100, B00011100, B00101100, B01001100,
    B01111110, B00001100, B00001100, B00000000
  },

  // 5
  {
    B01111110, B01100000, B01111100, B00000110,
    B00000110, B01100110, B00111100, B00000000
  },

  // 6
  {
    B00111100, B01100000, B01111100, B01100110,
    B01100110, B01100110, B00111100, B00000000
  },

  // 7
  {
    B01111110, B00000110, B00001100, B00011000,
    B00110000, B00110000, B00110000, B00000000
  },

  // 8
  {
    B00111100, B01100110, B01100110, B00111100,
    B01100110, B01100110, B00111100, B00000000
  },

  // 9
  {
    B00111100, B01100110, B01100110, B00111110,
    B00000110, B00001100, B00111000, B00000000
  }

};


// Agora a sequência pode ter até 7 imagens
byte* simbolos[3] = {
  quadrado,
  xis,
  circulo
};

int sequencia[TOTAL_FASES + SEQUENCIA_INICIAL - 1];


// ===== DISPLAY =====

void girar90(byte entrada[], byte saida[]) {

  for (int linha = 0; linha < 8; linha++) {

    saida[linha] = 0;

    for (int col = 0; col < 8; col++) {

      byte bit = (entrada[7 - col] >> (7 - linha)) & 1;

      saida[linha] |= bit << (7 - col);

    }
  }
}


void mostrarDesenho(byte desenho[]) {

  byte atual[8];
  byte temp[8];

  for (int i = 0; i < 8; i++) {
    atual[i] = desenho[i];
  }

  for (int r = 0; r < ROTACAO; r++) {

    girar90(atual, temp);

    for (int i = 0; i < 8; i++) {
      atual[i] = temp[i];
    }

  }

  for (int i = 0; i < 8; i++) {
    lc.setRow(0, i, atual[i]);
  }

}


// ===== COMUNICAÇÃO COM O SOFTWARE =====

void enviarResultado() {

  Serial.print("RESULT:");
  Serial.println(pontos);

}


// ===== LÓGICA DO JOGO =====

// Gera uma sequência nova para cada fase

void gerarSequencia(int quantidade) {

  Serial.print("Nova sequencia: ");

  for (int i = 0; i < quantidade; i++) {

    sequencia[i] = random(0, 3);

    Serial.print(nomes[sequencia[i]]);
    Serial.print(" ");

  }

  Serial.println();

}


// Mostra a sequência da fase atual

void mostrarSequencia(int quantidade) {

  for (int i = 0; i < quantidade; i++) {

    mostrarDesenho(simbolos[sequencia[i]]);

    delay(TEMPO_SIMBOLO);

    lc.clearDisplay(0);

    delay(TEMPO_PAUSA);

  }

}


// Lê um clique com debounce

int lerBotao() {

  while (true) {

    for (int b = 0; b < 3; b++) {

      if (digitalRead(pinos[b]) == LOW) {

        delay(20);

        if (digitalRead(pinos[b]) != LOW) {
          continue;
        }

        mostrarDesenho(simbolos[b]);

        unsigned long inicio = millis();

        while (millis() - inicio < 80) {

          if (digitalRead(pinos[b]) == LOW) {
            inicio = millis();
          }

        }

        lc.clearDisplay(0);

        Serial.print("Apertou: ");
        Serial.println(nomes[b]);

        return b;

      }

    }

  }

}


// ===== INÍCIO DO JOGO =====

// Retorna true se qualquer um dos três botões estiver apertado

bool algumBotaoApertado() {

  for (int b = 0; b < 3; b++) {

    if (digitalRead(pinos[b]) == LOW) {
      return true;
    }

  }

  return false;

}


// Fica piscando o símbolo de "play" até algum botão ser apertado

void esperarInicio() {

  Serial.println(">>> Aperte qualquer botao para iniciar");

  bool visivel = true;
  unsigned long ultimaTroca = millis();

  mostrarDesenho(iniciar);

  while (true) {

    // Pisca o símbolo sem travar a leitura dos botões
    unsigned long intervalo = visivel ? TEMPO_ESPERA_LIGADO : TEMPO_ESPERA_DESLIGADO;

    if (millis() - ultimaTroca >= intervalo) {

      visivel = !visivel;
      ultimaTroca = millis();

      if (visivel) {
        mostrarDesenho(iniciar);
      } else {
        lc.clearDisplay(0);
      }

    }

    // Botão apertado (com debounce)
    if (algumBotaoApertado()) {

      delay(20);

      if (algumBotaoApertado()) {
        break;
      }

    }

  }

  // Espera soltar o botão, para o clique não valer como resposta do jogo
  while (algumBotaoApertado()) {
  }

  delay(50);

  lc.clearDisplay(0);

  delay(400);

}


// ===== DERROTA =====

void perdeu() {

  Serial.println(">>> ERROU!");

  enviarResultado();

  mostrarDesenho(triste);

  delay(2000);

}


// ===== VITÓRIA =====

void ganhou() {

  pontos = PONTUACAO_VITORIA;

  Serial.println(">>> VENCEU!");

  enviarResultado();

  for (int i = 0; i < 4; i++) {

    mostrarDesenho(feliz);

    delay(400);

    lc.clearDisplay(0);

    delay(200);

  }

  mostrarDesenho(feliz);

  delay(2000);

}


// ===== PROGRAMA PRINCIPAL =====

void setup() {

  Serial.begin(9600);

  for (int b = 0; b < 3; b++) {
    pinMode(pinos[b], INPUT_PULLUP);
  }

  lc.shutdown(0, false);

  lc.setIntensity(0, 8);

  lc.clearDisplay(0);

  randomSeed(analogRead(A0));

}


// ===== LOOP PRINCIPAL =====

void loop() {

  // Espera um botão para começar a partida
  esperarInicio();

  pontos = 0;

  Serial.println(">>> NOVA PARTIDA");

  for (int fase = 1; fase <= TOTAL_FASES; fase++) {

    // Cada fase adiciona uma imagem
    int quantidade = SEQUENCIA_INICIAL + fase - 1;

    Serial.print("--- FASE ");
    Serial.println(fase);

    Serial.print("Quantidade de imagens: ");
    Serial.println(quantidade);


    // Gera uma sequência aleatória nova
    gerarSequencia(quantidade);


    // Mostra o número da fase

    mostrarDesenho(numeros[fase - 1]);

    delay(1000);

    lc.clearDisplay(0);

    delay(500);


    // Apresenta a sequência

    mostrarSequencia(quantidade);


    // Verifica as respostas

    for (int i = 0; i < quantidade; i++) {

      int resposta = lerBotao();

      if (resposta != sequencia[i]) {

        Serial.print("Esperado: ");
        Serial.println(nomes[sequencia[i]]);

        perdeu();

        return;

      }

    }


    // Fase concluída

    pontos += PONTOS_POR_FASE;

    Serial.print("Pontuacao atual: ");
    Serial.println(pontos);

    delay(600);

  }


  // Vitória

  ganhou();

}