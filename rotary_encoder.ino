#define SW 2 // Switch
#define DT 3 // Output A
#define CLK 4 // Output B
#define BAUD 9600 // Serial Baud
#define DEBOUNCEDELAY 1100

int counter = 0;

class ArduinoRotaryEncoder {
  public:
    ArduinoRotaryEncoder(int swPin, int dtPin, int clkPin, int serialBaud): sw(swPin), dt(dtPin), clk(clkPin) {}

    void setup() {
      pinMode(sw,INPUT);
      pinMode(dt,INPUT);
      pinMode(clk,INPUT);
      Serial.begin(BAUD);
      rotationPreviousState = digitalRead(dt);
    }

    void loop(){
      rotarySwitchLoop();
      rotationLoop();
    }

  private:
    int sw;
    int dt;
    int clk;
    // TODO: add debounce to circuit instead.
    int debounceDelay = DEBOUNCEDELAY;
    int rotationPreviousState;
    int toggleState = 1; // A rotary encoder's output is ACTIVE LOW. So we start with a HIGH toggled state.
    unsigned long lastToggleTime = 0;

    void rotarySwitchLoop() {
      if(digitalRead(sw) != LOW) return;

      if((millis() - lastToggleTime) > debounceDelay){
          lastToggleTime = millis();
          toggleState = !toggleState;
          Serial.println("TOGGLE LOGIC");
          Serial.println(toggleState);
      }
    }

    void rotationLoop(){
      int currentState = digitalRead(dt);
      if (currentState != rotationPreviousState){
        // If the CLK state is different than the DT state, that means the encoder is rotating clockwise
        if (digitalRead(clk) != currentState) { 
          counter ++;
        } else {
          counter --;
        }
        Serial.println(counter);
      } 
      rotationPreviousState = currentState; // Updates the previous state with the DT state
    }
}

rotaryEncoder = ArduinoRotaryEncoder(SW, DT, CLK, BAUD);

void setup() {
  rotaryEncoder.setup();
} 

void loop() {
  rotaryEncoder.loop();
}