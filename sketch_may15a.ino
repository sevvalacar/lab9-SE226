int LED1pin = 43;
int LED2pin = 44;
int LED3pin = 45;
int LED4pin = 46;


int button1pin = 41;
int button2pin = 40; 

bool systemON = false;
int mode = 1;

int prevButton1State = LOW;
int prevButton2State = LOW;

unsigned long previousMillis = 0;
bool blinkState = false;
int currentLED = 0;

void setup() {
  pinMode(LED1pin, OUTPUT);
  pinMode(LED2pin, OUTPUT);
  pinMode(LED3pin, OUTPUT);
  pinMode(LED4pin, OUTPUT);

  
  pinMode(button1pin, INPUT);
  pinMode(button2pin, INPUT);
}

void loop() {
  int button1State = digitalRead(button1pin);
  int button2State = digitalRead(button2pin);

  
  if (button1State == HIGH && prevButton1State == LOW) {
    delay(50); 
    systemON = !systemON;
    if (!systemON) {
      allLEDsOff();
    }
  }

  
  if (button2State == HIGH && prevButton2State == LOW) {
    delay(50); 
    mode++;
    if (mode > 3) {
      mode = 1;
    }
    currentLED = 0;
    blinkState = false;
    allLEDsOff();
  }

  prevButton1State = button1State;
  prevButton2State = button2State;

  if (systemON) {
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= 500) {
      previousMillis = currentMillis;

      if (mode == 1) { 
        blinkState = !blinkState;
        digitalWrite(LED1pin, blinkState);
        digitalWrite(LED2pin, blinkState);
        digitalWrite(LED3pin, blinkState);
        digitalWrite(LED4pin, blinkState);
      } 
      else if (mode == 2) {
        allLEDsOff();
        if (currentLED == 0) digitalWrite(LED1pin, HIGH);
        else if (currentLED == 1) digitalWrite(LED2pin, HIGH);
        else if (currentLED == 2) digitalWrite(LED3pin, HIGH);
        else if (currentLED == 3) digitalWrite(LED4pin, HIGH);
        
        currentLED = (currentLED + 1) % 4;
      } 
      else if (mode == 3) { 
        allLEDsOff();
        if (currentLED == 0) digitalWrite(LED4pin, HIGH);
        else if (currentLED == 1) digitalWrite(LED3pin, HIGH);
        else if (currentLED == 2) digitalWrite(LED2pin, HIGH);
        else if (currentLED == 3) digitalWrite(LED1pin, HIGH);
        
        currentLED = (currentLED + 1) % 4;
      }
    }
  }
}

void allLEDsOff() {
  digitalWrite(LED1pin, LOW);
  digitalWrite(LED2pin, LOW);
  digitalWrite(LED3pin, LOW);
  digitalWrite(LED4pin, LOW);
}