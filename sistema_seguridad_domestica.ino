// ===== Sistema de seguridad doméstica - Arduino UNO =====
// SIMULACION: 1 = Proteus, 0 = armado real
#define SIMULACION 0

#define PIN_PIR      2    // INT0
#define PIN_PUERTA   3    // INT1
#define PIN_TRIG     9
#define PIN_ECHO     10
#define PIN_GAS      A0
#define PIN_BUZZER   8
#define LED_VERDE    5
#define LED_ROJO     6
#define LED_AMARILLO 7

#if SIMULACION
  const unsigned long WARMUP_MS = 1000;
  const unsigned long REBOTE_MS = 0;
#else
  const unsigned long WARMUP_MS = 30000;   // PIR y MQ-2 necesitan calentar
  const unsigned long REBOTE_MS = 50;
#endif

const int           UMBRAL_GAS  = 600;     // 0-1023, calibrar en físico
const int           UMBRAL_DIST = 30;      // cm
const unsigned long MANTENER_MS = 5000;    // duración de alerta tras el PIR

volatile bool          puertaAbierta = false;
volatile unsigned long tPIR = 0;
volatile unsigned long tPuerta = 0;

int  gas  = 0;
long dist = 999;
unsigned long tLectura = 0, tSerial = 0;

// ---------- Interrupciones ----------
void isrPIR() {
  tPIR = millis();
}

void isrPuerta() {
  unsigned long t = millis();
  if (t - tPuerta >= REBOTE_MS) {
    tPuerta = t;
    puertaAbierta = (digitalRead(PIN_PUERTA) == HIGH);  // HIGH = imán lejos = abierta
  }
}

// ---------- HC-SR04 ----------
long medirUna() {
  digitalWrite(PIN_TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long d = pulseIn(PIN_ECHO, HIGH, 30000UL);   // máx. 30 ms
  if (d == 0) return 999;                      // sin eco
  return (long)(d * 0.0343 / 2.0);             // cm
}

long leerDistancia() {
  long suma = 0;
  for (int i = 0; i < 3; i++) suma += medirUna();
  return suma / 3;
}

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_PUERTA, INPUT_PULLUP);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);

  Serial.println(F("Calentando sensores..."));
  unsigned long ini = millis();
  while (millis() - ini < WARMUP_MS) {
    digitalWrite(LED_AMARILLO, (millis() / 300) % 2);
  }
  digitalWrite(LED_AMARILLO, LOW);

  puertaAbierta = (digitalRead(PIN_PUERTA) == HIGH);   // estado inicial
  attachInterrupt(digitalPinToInterrupt(PIN_PIR),    isrPIR,    RISING);
  attachInterrupt(digitalPinToInterrupt(PIN_PUERTA), isrPuerta, CHANGE);

  Serial.println(F("pir,puerta,dist_cm,gas,estado"));
}

// ---------- Loop ----------
void loop() {
  unsigned long ahora = millis();

  if (ahora - tLectura >= 200) {
    tLectura = ahora;
    gas  = analogRead(PIN_GAS);
    dist = leerDistancia();
  }

  noInterrupts();
  unsigned long tp = tPIR;
  bool abierta = puertaAbierta;
  interrupts();

  bool pirActivo = (tp > 0) && (ahora - tp < MANTENER_MS);
  bool humo      = gas > UMBRAL_GAS;
  bool intruso   = abierta || pirActivo;
  bool cerca     = dist < UMBRAL_DIST;

  digitalWrite(LED_AMARILLO, humo);
  digitalWrite(LED_ROJO, intruso);
  digitalWrite(LED_VERDE, !(humo || intruso || cerca));

  // Buzzer: humo = continuo | intruso = rápido | cerca = lento
  bool buz = false;
  if (humo)         buz = true;
  else if (intruso) buz = (ahora / 100) % 2;
  else if (cerca)   buz = (ahora / 400) % 2;
  digitalWrite(PIN_BUZZER, buz);

  if (ahora - tSerial >= 500) {
    tSerial = ahora;
    const char* estado = humo ? "HUMO" : intruso ? "INTRUSO" : cerca ? "CERCA" : "NORMAL";
    Serial.print(pirActivo ? 1 : 0); Serial.print(',');
    Serial.print(abierta ? 1 : 0);   Serial.print(',');
    Serial.print(dist);              Serial.print(',');
    Serial.print(gas);               Serial.print(',');
    Serial.println(estado);
  }
}
