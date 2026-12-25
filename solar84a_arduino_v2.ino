#define bt Serial   // HC-05 TXD -> D0, HC-05 RXD -> D1 (upload karte waqt dono taar nikaalein)

// Apni wiring ke hisaab se pins badlein
const int IN1 = 4, IN2 = 5, IN3 = 6, IN4 = 7, PUMP = 8, SPONGE = 9;
const int ENA = 3, ENB = 11;          // speed: L298N ke ENA, ENB (jumper hata kar)
const int RELAY_ON = LOW, RELAY_OFF = HIGH;  // active-low relay
unsigned long lastRx = 0;

void drive(int a, int b, int c, int d) {
  digitalWrite(IN1, a); digitalWrite(IN2, b);
  digitalWrite(IN3, c); digitalWrite(IN4, d);
}

void setSpeed(int v) {
  analogWrite(ENA, v);
  analogWrite(ENB, v);
}

void stopAll() {
  drive(0, 0, 0, 0);
  digitalWrite(PUMP, RELAY_OFF);
  digitalWrite(SPONGE, RELAY_OFF);
}

void setup() {
  stopAll();                               // pehle OFF value, phir OUTPUT (boot par jhatka nahi)
  for (int p = IN1; p <= SPONGE; p++) pinMode(p, OUTPUT);
  stopAll();
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  setSpeed(255);
  bt.begin(9600);
}

void loop() {
  while (bt.available()) {
    char c = bt.read();
    lastRx = millis();
    if (c == 'F') drive(1, 0, 1, 0);
    else if (c == 'B') drive(0, 1, 0, 1);
    else if (c == 'L') drive(0, 1, 1, 0);
    else if (c == 'R') drive(1, 0, 0, 1);
    else if (c == 'S') drive(0, 0, 0, 0);
    else if (c == 'P') digitalWrite(PUMP, RELAY_ON);
    else if (c == 'p') digitalWrite(PUMP, RELAY_OFF);
    else if (c == 'W') digitalWrite(SPONGE, RELAY_ON);
    else if (c == 'w') digitalWrite(SPONGE, RELAY_OFF);
    else if (c == 'X') stopAll();
    else if (c == '1') setSpeed(150);
    else if (c == '2') setSpeed(200);
    else if (c == '3') setSpeed(255);
  }
  if (millis() - lastRx > 1000) stopAll();   // signal gaya to sab band
}
