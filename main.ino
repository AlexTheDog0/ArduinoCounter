// -------- SEGMENT PINS (your mapping) --------
// Order:
// 2  - a
// 4  - b
// 11 - c
// 9  - dp
// 8  - e
// 3  - f
// 12 - g
// 10 - d
const int segPins[] = {2, 4, 11, 9, 8, 3, 12, 10};
const int arrSegPinsSize = sizeof(segPins) / sizeof(segPins[0]);

// -------- DIGIT PINS --------
// const int digit1 = 5; // D1
// const int digit3 = 6; // D3
//d1,d2,d3,d4
const int digitPins[] = {5,7,6,13};
int currentDigit = 0;
const int amountOfDigits = sizeof(digitPins) / sizeof(digitPins[0]);

const int variantOfNumbers = 10;
// Order in each row: a, b, c, dp, e, f, g, d
byte numbers[variantOfNumbers][arrSegPinsSize] = {
  {1, 1, 1, 0, 1, 1, 0, 1}, // 0
  {0, 1, 1, 0, 0, 0, 0, 0}, // 1
  {1, 1, 0, 0, 1, 0, 1, 1}, // 2
  {1, 1, 1, 0, 0, 0, 1, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1, 0}, // 4
  {1, 0, 1, 0, 0, 1, 1, 1}, // 5
  {1, 0, 1, 0, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0, 0}, // 7
  {1, 1, 1, 0, 1, 1, 1, 1}, // 8
  {1, 1, 1, 0, 0, 1, 1, 1}  // 9
};

unsigned long currentTime = 0;
unsigned long lastTime = 0;
int interval = 50;

void setup() {
  // segments
  for (int i = 0; i < arrSegPinsSize; i++) {
    pinMode(segPins[i], OUTPUT);
  }

  // digits
  for(int i = 0; i < amountOfDigits; i++) {
    pinMode(digitPins[i], OUTPUT);
  }

  turnOffDigits();

  Serial.begin(9600);
}

void turnOffDigit(int digit) {
  digitalWrite(digitPins[digit], HIGH);
}

void turnOffDigits() {
  for(int i = 0; i < amountOfDigits; i++) {
    //HIGH because LED has common cathode
    turnOffDigit(i);
  }
}

void showNumber(int digit,int num) {
  turnOffDigits();
  // write segments for selected number
  for (int i = 0; i < arrSegPinsSize; i++) {
    digitalWrite(segPins[i], numbers[num][i]);
  }

  //Count on specified (D1,D2 etc.) digit
  digitalWrite(digitPins[digit], LOW);
  delay(1);
  turnOffDigit(digit);
}

int counter = 0;

void loop() {
  currentTime = millis();

  if (currentTime - lastTime >= interval) {
      lastTime = currentTime;

      if(counter < 9999) {
        counter++;
      }
  }

  int ones = counter % 10;
  int tens = (counter / 10) % 10;
  int hundreds = (counter / 100) % 10;
  int thousands = (counter / 1000) % 10;
  currentDigit = 0;

  // Thousands
  if(thousands > 0) {
    showNumber(currentDigit,thousands);
    currentDigit++;
  }

  // Hundreds
  if(hundreds > 0 || thousands) {
    showNumber(currentDigit,hundreds);
    currentDigit++;
  }

  // Tens
  if(tens > 0 || hundreds || thousands) {
    showNumber(currentDigit,tens);
    currentDigit++;
  }

  // Ones
  showNumber(currentDigit,ones);
}
