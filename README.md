<div align="justify">

# Semáforo com Arduino

&emsp; Esta atividade tem como contexto um estágio fictício no Departamento de Engenharia de Trânsito, onde a missão é controlar o fluxo de veículos e pedestres em uma via movimentada do bairro Butantã.<br><br>&emsp; O desafio proposto consiste em montar e programar um semáforo funcional utilizando Arduino, aplicando conceitos de **Programação Orientada a Objetos (POO)** e **ponteiros**, de forma a simular o comportamento real de um sistema de controle de tráfego.

## Lógica do Funcionamento

O semáforo segue o ciclo padrão de cores e tempos:

- **Vermelho:** 6 segundos
- **Verde:** 4 segundos
- **Amarelo:** 2 segundos

A sequência é repetida continuamente para simular o comportamento de um semáforo real.

## Tutorial da Montagem

### 1. Componentes Utilizados

- 1x Arduino UNO
- 1x Protoboard
- 3x LEDs (Vermelho, Amarelo e Verde)
- 1x Resistor de 1KΩ
- 7x Jumpers (fios de conexão)

### 2. Conexões

| LED      | Pino Digital | Resistor | Observação                   |
| -------- | ------------ | -------- | ---------------------------- |
| Vermelho | 8            | 1KΩ      | Representa o sinal de “pare” |
| Amarelo  | 7            | 1KΩ      | Indica atenção/transição     |
| Verde    | 6            | 1KΩ      | Indica sinal livre (“siga”)  |

**GND:** Todos os resistores conectam seus terminais negativos ao barramento GND da protoboard.  
**Vias:** Cada LED deve ter seu terminal positivo conectado ao respectivo pino digital no Arduino.

### 3. Justificativas da Montagem

- Um **Resistor de 220 Ω** foi utilizado para limitar a corrente e evitar danos aos LEDs.
- A disposição dos LEDs (vermelho, amarelo, verde) segue o padrão visual de um semáforo real.
- O uso de POO no código garante melhor organização e reuso da lógica de controle das luzes.
- O uso de **ponteiros** foi aplicado para ilustrar seu funcionamento e importância prática na linguagem C, permitindo o controle direto dos objetos que representam os LEDs.

## Código

&emsp; O código desenvolvido implementa a sequência de acendimento das luzes utilizando uma classe `TrafficLight`, com ponteiro para alternar entre os LEDs.<br><br>&emsp; Cada cor é acionada pelo tempo correspondente, garantindo o comportamento contínuo do semáforo.

```cpp
class Led {
  uint8_t pin;
  bool state;
public:
  Led(uint8_t p): pin(p), state(false) {}
  void begin() { pinMode(pin, OUTPUT); off(); }
  void on()  { digitalWrite(pin, HIGH); state = true; }
  void off() { digitalWrite(pin, LOW);  state = false; }
  bool isOn() const { return state; }
};

enum State { RED_STATE, GREEN_STATE, YELLOW_STATE };

class TrafficLight {
  Led* red;       // pointer to red LED
  Led* green;     // pointer to green LED
  Led* yellow;    // pointer to yellow LED
  State state;
  unsigned long stateStart;

  static const unsigned long RED_DURATION   = 6000UL;
  static const unsigned long GREEN_DURATION = 4000UL;
  static const unsigned long YELLOW_DURATION= 2000UL;

public:
  TrafficLight(Led* r, Led* g, Led* y)
    : red(r), green(g), yellow(y), state(RED_STATE), stateStart(0) {}

  void begin() {
    if (red)   red->begin();
    if (green) green->begin();
    if (yellow) yellow->begin();
    enterState(RED_STATE);
  }

  void update() {
    unsigned long now = millis();
    unsigned long elapsed = now - stateStart;
    switch (state) {
      case RED_STATE:
        if (elapsed >= RED_DURATION) enterState(GREEN_STATE);
        break;
      case GREEN_STATE:
        if (elapsed >= GREEN_DURATION) enterState(YELLOW_STATE);
        break;
      case YELLOW_STATE:
        if (elapsed >= YELLOW_DURATION) enterState(RED_STATE);
        break;
    }
  }

private:
  void enterState(State s) {
    state = s;
    stateStart = millis();
    if (red)   red->off();
    if (green) green->off();
    if (yellow) yellow->off();
    if (s == RED_STATE && red)    red->on();
    if (s == GREEN_STATE && green) green->on();
    if (s == YELLOW_STATE && yellow) yellow->on();
  }
};

Led ledRed(8);
Led ledGreen(6);
Led ledYellow(7);
TrafficLight* traffic = nullptr; // pointer to TrafficLight object

void setup() {
  traffic = new TrafficLight(&ledRed, &ledGreen, &ledYellow); // dynamically allocates memory and stores address in pointer
  traffic->begin(); // uses pointer to access class methods
}

void loop() {
  if (traffic) traffic->update(); // pointer used to call method continuously
}
```

## Demonstração

https://youtu.be/5SWa6SBnd6k

## Lista dos Componentes

| Componente   | Especificação Técnica       | Quantidade |
| ------------ | --------------------------- | ---------- |
| Arduino UNO  | Microcontrolador ATmega328P | 1x         |
| LED Vermelho | 2V / 20mA                   | 1x         |
| LED Amarelo  | 2V / 20mA                   | 1x         |
| LED Verde    | 2V / 20mA                   | 1x         |
| Resistores   | 220 Ω ±5%                   | 1x         |
| Protoboard   | 400 pontos                  | 1x         |
| Jumpers      | Macho-Femea                 | 6x         |
| Jumpers      | Macho-Macho                 | 1x         |

</div>
