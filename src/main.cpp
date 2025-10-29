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
