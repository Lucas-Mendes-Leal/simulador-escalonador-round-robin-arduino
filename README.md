# Simulador de Escalonador de Processos Round-Robin (Arduino + NeoPixel)

Simulação visual e interativa de um **escalonador de processos Round-Robin com bloqueio por E/S (I/O)** desenvolvida em **C++ (Arduino)** na plataforma **Tinkercad Circuits**, como projeto acadêmico da disciplina de **Sistemas Computacionais e Segurança**.

- **Simulação pública no Tinkercad:** [Abrir Simulador de Escalonador de Processos (R.R)](https://www.tinkercad.com/things/1VoY56B2DJk-simulador-de-escalonador-de-processos-rr)
- **Código-fonte preservado:** [src/escalonador_round_robin.ino](src/escalonador_round_robin.ino)

---

## Contexto Acadêmico e Proposta Original vs. Solução Desenvolvida

Durante a disciplina de **Sistemas Computacionais e Segurança**, foram estudados a organização da memória RAM, pilhas (*stack*) e os algoritmos de escalonamento de processos em Sistemas Operacionais (FIFO, SJF, Round-Robin, entre outros).

### Proposta Base da Aula
Na atividade guiada pelo professor ([vídeo de referência da aula base](https://www.youtube.com/watch?v=hd-WSBXqFrg)), a representação física do escalonamento seria montada no Tinkercad com:
- **Arduino Uno + Protoboard**;
- **2 LEDs simples** (um **vermelho** no pino `13` e um **azul** no pino `12`) com resistores de `220 Ω`, alternando sinais (`digitalWrite` + `delay`) para ilustrar apenas a entrada e saída básica de execução.

### Iniciativa Própria: Evolução para 4 Estados + Hardware NeoPixel + I/O Real
Para demonstrar na prática **o ciclo de vida completo de vários processos concorrendo à CPU** — e não apenas um liga/desliga binário — decidi ir além do modelo base:
- **Substituição dos 2 LEDs por 4 fitas NeoPixel de 4 LEDs (`16 LEDs` ao todo):** cada fita representa **1 processo**, e cada um dos 4 LEDs da fita representa **1 estado** do processo na fila, tudo endereçado por **um único pino digital (`D6`)** em cascata (*daisy-chain*).
- **Modelagem Orientada a Objetos (`class Processo`):** cada processo encapsula ID, tempo total, tempo restante, estado atual e cálculo linear de sua faixa de LEDs (`id * 4`).
- **Simulação de Bloqueio por E/S (I/O) via Monitor Serial:** com `10%` de probabilidade após um quantum, um processo pode entrar no estado de **Espera** (LED Ciano/Azul) aguardando uma entrada do usuário pelo Monitor Serial (`Serial.available()`), retornando para **Pronto** somente após o envio de dados — exatamente como uma interrupção de entrada/saída em um SO real.

---

## Capturas de Tela

### Montagem do Circuito (Arduino Uno + 4 Barras NeoPixel 4 LEDs)
![Montagem do Circuito](docs/screenshots/01-circuito-montagem.jpg)

### 1. Início da Execução (Processo 1 Executando em Verde, Demais Prontos em Amarelo)
![Início da Execução](docs/screenshots/02-inicio-execucao.jpg)

### 2. Bloqueio por E/S (Processo 3 em Espera — LED Ciano/Azul Aguardando Entrada Serial)
![Processo em Espera](docs/screenshots/03-processo-em-espera-io.jpg)

### 3. Desbloqueio após Entrada Serial e Processos Finalizados (Vermelho / Verde / Amarelo)
![Desbloqueio e Finalizados](docs/screenshots/04-desbloqueio-e-finalizados.jpg)

### 4. Fim do Ciclo (Todos os Processos Finalizados em Vermelho antes do Reinício)
![Todos Finalizados](docs/screenshots/05-todos-finalizados.jpg)

---

## Máquina de Estados e Mapeamento Visual (NeoPixel)

Cada barra NeoPixel 4 exibe **apenas 1 LED aceso por vez**, indicando em qual estado o respectivo processo se encontra:

| Índice do LED na Fita | Cor | Estado | Significado no Escalonador |
| :---: | :--- | :--- | :--- |
| `+0` | **Verde** (`0, 255, 0`) | `Executando` | Processo detém a CPU durante o `QUANTUM` (`2000 ms`) |
| `+1` | **Amarelo** (`255, 255, 0`) | `Pronto` | Processo aguarda sua vez na fila circular Round-Robin |
| `+2` | **Ciano / Azul** (`0, 255, 255`) | `Espera` | Processo bloqueado aguardando entrada manual via Monitor Serial |
| `+3` | **Vermelho** (`255, 0, 0`) | `Finalizado` | Tempo restante zerado; processo encerrado até o próximo ciclo |

```mermaid
stateDiagram-v2
    [*] --> Pronto: Inicializacao do Processo
    Pronto --> Executando: Selecionado na fila (Quantum = 2000 ms)
    Executando --> Espera: Bloqueio por E/S (PROB_ESPERA = 10%)
    Espera --> Pronto: Usuario envia entrada no Monitor Serial
    Executando --> Pronto: Fim do quantum com tempoRestante > 0
    Executando --> Finalizado: tempoRestante <= 0
    Finalizado --> Pronto: Todos finalizados (reinicio do ciclo)
```

---

## Arquitetura de Hardware e Pinagem

| Componente | Ligação no Circuito | Observação |
| :--- | :--- | :--- |
| **Arduino Uno R3 (`5V` / `GND`)** | Barramento `+` / `-` da protoboard | Alimenta todas as 4 fitas NeoPixel em paralelo |
| **Arduino Uno Pino Digital `6`** | `DIN` da Fita 1 (Processo 1) | Sinal de dados único (`PIN = 6`) com biblioteca `Adafruit_NeoPixel` |
| **Cascata NeoPixel (`DO` → `DIN`)** | Fita 1 `DO` → Fita 2 `DIN` → Fita 3 `DIN` → Fita 4 `DIN` | Endereçamento contínuo de `0` a `15` (`NUMPIXELS = 16`) |

---

## Carga Inicial e Parâmetros da Simulação

| Processo | ID Interno | LEDs na Fita | Tempo Total Inicial (`ms`) | Quantum (`ms`) | Probabilidade de Espera (I/O) |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Processo 1** | `0` | `0..3` | `6000` | `2000` | `10%` |
| **Processo 2** | `1` | `4..7` | `8000` | `2000` | `10%` |
| **Processo 3** | `2` | `8..11` | `4000` | `2000` | `10%` |
| **Processo 4** | `3` | `12..15` | `7000` | `2000` | `10%` |

Durante a execução, a função `Processo::imprimirTabela()` exibe no Monitor Serial o acompanhamento de cada fatia de tempo executada (`ID | Tempo Total | Tempo Restante | Estado`).

---

## Como Executar e Testar

### Opção 1 — Online no Tinkercad (Recomendado)
1. Acesse o projeto no Tinkercad: [Simulador de Escalonador de Processos (R.R)](https://www.tinkercad.com/things/1VoY56B2DJk-simulador-de-escalonador-de-processos-rr).
2. Clique em **Simular** e depois em **Iniciar simulação** (abra **Código > Monitor serial** para acompanhar a tabela em tempo real).
3. Observe os LEDs mudando de estado a cada `2000 ms` e, quando surgir a mensagem `"Processo X entrou em espera. Digite algo para continuar..."`, envie qualquer texto + `Enter` no Monitor Serial para desbloquear o processo.

### Opção 2 — Arduino IDE + Hardware Físico
1. Instale a biblioteca **Adafruit NeoPixel** pelo *Gerenciador de Bibliotecas* da Arduino IDE.
2. Abra o arquivo [src/escalonador_round_robin.ino](src/escalonador_round_robin.ino), monte a ligação conforme a tabela de pinagem e faça o upload para o Arduino Uno.
   *(Em placas físicas reais, recomenda-se ajustar `Serial.begin(20000);` para `9600` ou `115200` no código e no Monitor Serial, além de adicionar um resistor de ~`330–470 Ω` na linha de dados do pino `6` e capacitor na alimentação das fitas.)*

---

## Observações Técnicas (Código Original Preservado)

O arquivo [src/escalonador_round_robin.ino](src/escalonador_round_robin.ino) foi preservado **exatamente como desenvolvido originalmente para a disciplina**. Alguns comportamentos conhecidos ficaram registrados para referência e possível evolução futura:

1. **Taxa Serial (`Serial.begin(20000);`):** o simulador do Tinkercad aceita `20000` baud sem restrição, mas em placas Arduino Uno reais ou na Arduino IDE o valor padrão compatível é `9600` (ou `115200`).
2. **Tempo restante negativo na tabela:** como `imprimirTabela()` é chamado antes da checagem `if (tempoRestante <= 0)`, processos cujo `tempoTotal` não é múltiplo exato de `QUANTUM` (como o Processo 4 com `7000 ms`) exibem `-1000` e estado `"Executando"` na última tabela impressa antes de transicionar para `"Finalizado"`.
3. **Pausa longa e atualização de `tempoTotal` no reinício:** ao finalizar todos os processos, `delay(100000);` aguarda `100` segundos antes de reiniciar os ciclos, e o reinício sorteia novo `tempoRestante = random(4000, 8000);` sem atualizar o atributo `tempoTotal` exibido na primeira coluna da tabela.

---

## Licença

Distribuído sob a licença MIT. Consulte [LICENSE](LICENSE) para mais detalhes.

---

## Autor

**Lucas Mendes Leal**  
[GitHub](https://github.com/Lucas-Mendes-Leal)
