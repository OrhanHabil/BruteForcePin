#define START_PIN 170

#define BUTTON_P 9
#define BUTTON_UP 8
#define OUT_POWER 10
#define PRESSED_MS 75
#define AFTER_MS 125
#define POWER_RESET_MS 60000UL  // 60 seconds

int GetDigit(int number, int digit_index)
{
    // Extract the digit from 0 = most significant to 3 = least significant
    int divisor = 1;
    for (int i = 0; i < 3 - digit_index; i++)
        divisor *= 10;
    return (number / divisor) % 10;
}

void PowerOn(void) {
  digitalWrite(OUT_POWER, HIGH);
  delay(2000);
}

void PowerOff(void) {
  digitalWrite(OUT_POWER, LOW);
  delay(1000);
}

void EnterPin(int pin) {
  delay(500);
  digitalWrite(BUTTON_P, HIGH);
  delay(2000);
  digitalWrite(BUTTON_P, LOW);
  delay(AFTER_MS);
  for(int i = 0; i < 4; i++){
    int digit = GetDigit(pin, i);
    for(int n = 0; n < digit; n++){
      digitalWrite(BUTTON_UP, HIGH);
      delay(PRESSED_MS);
      digitalWrite(BUTTON_UP, LOW);
      delay(AFTER_MS);
    }
    digitalWrite(BUTTON_P, HIGH);
    delay(PRESSED_MS);
    digitalWrite(BUTTON_P, LOW);
    delay(AFTER_MS);
  }
}

void setup() {
  // put your setup code here, to run once:
  pinMode(BUTTON_P, OUTPUT);
  pinMode(BUTTON_UP, OUTPUT);
  pinMode(OUT_POWER, OUTPUT);
}

void loop() {
  PowerOn();
  unsigned long powerOnMillis = millis();

  for(int counter = START_PIN; counter < 10000; counter++){
    // If 60s expired before trying this PIN, reset power
    if (millis() - powerOnMillis >= POWER_RESET_MS) {
      PowerOff();
      PowerOn();
      powerOnMillis = millis();
    }

    EnterPin(counter);
    delay(100);

    // If 60s expired after trying this PIN, reset power
    if (millis() - powerOnMillis >= POWER_RESET_MS) {
      PowerOff();
      PowerOn();
      powerOnMillis = millis();
    }
  }
}
