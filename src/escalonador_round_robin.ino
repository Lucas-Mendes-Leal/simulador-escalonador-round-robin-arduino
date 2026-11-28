#include <Adafruit_NeoPixel.h>

const int PIN = 6;
const int NUMPIXELS = 16;   
const int QUANTUM = 2000;   
const int PROB_ESPERA = 10; 

const String estados[4] = {"Executando", "Pronto", "Espera", "Finalizado"};

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

class Processo {
  public:
    int id;
    int tempoTotal;
    int tempoRestante;
    String estado;

    Processo(int _id, int _tempo) {
      id = _id;
      tempoTotal = _tempo;
      tempoRestante = tempoTotal;
      estado = estados[1]; 
    }

    int posicaoLed() {
      return id * 4;
    }

  
    void atualizarLed() {
      int ledsProcesso = posicaoLed();


      for (int i = 0; i < 4; i++) {
        pixels.setPixelColor(ledsProcesso + i, pixels.Color(0, 0, 0));
      }

      if (estado == estados[0]) {            
        pixels.setPixelColor(ledsProcesso + 0, pixels.Color(0, 255, 0));   // Verde
      } else if (estado == estados[1]) {     
        pixels.setPixelColor(ledsProcesso + 1, pixels.Color(255, 255, 0)); // Amarelo
      } else if (estado == estados[2]) {      
        pixels.setPixelColor(ledsProcesso + 2, pixels.Color(0, 255, 255)); // Ciano
      } else if (estado == estados[3]) {      
        pixels.setPixelColor(ledsProcesso + 3, pixels.Color(255, 0, 0));   // vermelho
      }
      pixels.show();
    }


    void executarQuantum() {
  
      if (estado == estados[2] || estado == estados[3]) return;

      estado = estados[0];
      atualizarLed();
      delay(QUANTUM);

 
      if (random(0, 100) < PROB_ESPERA) {
        estado = estados[2];
        atualizarLed();
        Serial.print("Processo ");
        Serial.print(id + 1);
        Serial.println(" entrou em espera. Digite algo para continuar...");
        return;
      }

      tempoRestante -= QUANTUM;
      imprimirTabela();

      if (tempoRestante <= 0) {
        estado = estados[3]; 
      } else {
        estado = estados[1]; 
      }

      atualizarLed();
      
    }


    bool verificarEntrada() {
      if (estado == estados[2] && Serial.available() > 0) {
        String entrada = Serial.readStringUntil('\n');
        Serial.print("Processo ");
        Serial.print(id + 1);
        Serial.println(" saiu do estado de espera.");
        estado = estados[1]; 
        atualizarLed();
        return true;
      }
      return false;
    }
  
  static void imprimirTabela();
};


Processo processos[4] = {
  Processo(0, 6000),
  Processo(1, 8000),
  Processo(2, 4000),
  Processo(3, 7000)
};


void Processo::imprimirTabela() {
  Serial.println("\n---------------------------------------------");
  Serial.println(" ID | Tempo Total | Tempo Restante | Estado");
  Serial.println("---------------------------------------------");
  for (int i = 0; i < 4; i++) {
    Serial.print("  ");
    Serial.print(processos[i].id + 1);
    Serial.print("  |      ");
    Serial.print(processos[i].tempoTotal);
    Serial.print("     |       ");
    Serial.print(processos[i].tempoRestante);
    Serial.print("      | ");
    Serial.println(processos[i].estado);
  }
  Serial.println("---------------------------------------------\n");
}

void setup() {
  Serial.begin(20000);
  pixels.begin();
  pixels.clear();
  pixels.show();
  randomSeed(analogRead(0));

  Serial.println("Iniciando escalonador Round-Robin com I/O...");


  for (int i = 0; i < 4; i++) {
    processos[i].atualizarLed();
  }
}

void loop() {
  bool todosFinalizados = true;

  
  for (int i = 0; i < 4; i++) {
    processos[i].verificarEntrada();
  }

 
  for (int i = 0; i < 4; i++) {
    if (processos[i].estado == estados[1]) {
      todosFinalizados = false;
      processos[i].executarQuantum();
    } else if (processos[i].estado != estados[3]) {
      todosFinalizados = false;
    }
  }

  if (todosFinalizados) {
    Serial.println("\n Todos os processos finalizaram! Reiniciando...\n");
    delay(100000);
    for (int i = 0; i < 4; i++) {
      processos[i].tempoRestante = random(4000, 8000);
      processos[i].estado = estados[1]; 
      processos[i].atualizarLed();
    }
  }
}
