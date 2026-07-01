#include <RH_ASK.h>
#include <SPI.h> // Required for RadioHead
#include <Bounce2.h>

RH_ASK driver(2000, 11, 12); // Speed, RX, TX

// Button pins
const int dotButtonPin = 2;
const int dashButtonPin = 5;
const int spaceButtonPin = 6;
const int clearButtonPin = 7;

// Debounce objects
Bounce dotButton = Bounce();
Bounce dashButton = Bounce();
Bounce spaceButton = Bounce();
Bounce clearButton = Bounce();

void setup() {
  Serial.begin(9600);
  if (!driver.init()) {
    Serial.println("RF driver init failed");
  }

  // Setup buttons with internal pull-up resistors
  pinMode(dotButtonPin, INPUT_PULLUP);
  pinMode(dashButtonPin, INPUT_PULLUP);
  pinMode(spaceButtonPin, INPUT_PULLUP);
  pinMode(clearButtonPin, INPUT_PULLUP);

  // Attach buttons to Bounce instances
  dotButton.attach(dotButtonPin);
  dotButton.interval(25);

  dashButton.attach(dashButtonPin);
  dashButton.interval(25);

  spaceButton.attach(spaceButtonPin);
  spaceButton.interval(25);

  clearButton.attach(clearButtonPin);
  clearButton.interval(25);
}

void loop() {
  dotButton.update();
  dashButton.update();
  spaceButton.update();
  clearButton.update();

  if (dotButton.fell()) {
    sendSymbol('.');
  }

  if (dashButton.fell()) {
    sendSymbol('-');
  }

  if (spaceButton.fell()) {
    sendSymbol(' ');
  }

  if (clearButton.fell()) {
    sendSymbol('C');
  }
}

void sendSymbol(char symbol) {
  driver.send((uint8_t *)&symbol, 1);
  driver.waitPacketSent();
  Serial.print("Sent: ");
  Serial.println(symbol);
}
