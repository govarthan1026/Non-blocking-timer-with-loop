const uint8_t BLUE_PIN  = 26;
const uint8_t GREEN_PIN = 27;

const uint32_t BLUE_MS  = 500;   // toggle interval
const uint32_t GREEN_MS = 200;

hw_timer_t *timer = NULL;
volatile uint32_t ticks = 0;     // milliseconds, counted by the timer

void IRAM_ATTR onTick() {
  ticks = ticks + 1;             // keep the ISR tiny
}

uint32_t lastBlue = 0, lastGreen = 0;
bool blueOn = false, greenOn = false;

void setup() {
  Serial.begin(115200);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);

  timer = timerBegin(1000000);             // 1 MHz: 1 count = 1 us
  timerAttachInterrupt(timer, &onTick);
  timerAlarm(timer, 1000, true, 0);        // interrupt every 1 ms, repeat
}

void loop() {
  uint32_t now = ticks;

  if (now - lastBlue >= BLUE_MS) {
    lastBlue += BLUE_MS;                   // += prevents drift
    blueOn = !blueOn;
    digitalWrite(BLUE_PIN, blueOn);
    Serial.printf("BLUE  at %lu us\n", micros());
  }

  if (now - lastGreen >= GREEN_MS) {
    lastGreen += GREEN_MS;
    greenOn = !greenOn;
    digitalWrite(GREEN_PIN, greenOn);
    Serial.printf("GREEN at %lu us\n", micros());
  }
}
