// SmartCounter — Arduino UNO
// HC-SR04: TRIG=9, ECHO=10
// Decenas: A=A0, F=A1, B=A2, G=A3, E=11, C=12, D=13
// Unidades: A=2,  F=3,  B=4,  G=5,  E=6,  C=7,  D=8

// ── Pines ────────────────────────────────────────────────
const int TRIG = 9;
const int ECHO = 10;

//                    A    B    C    D    E    F    G
int pinsDecenas[]  = {A0,  A2,  12,  13,  11,  A1,  A3};
int pinsUnidades[] = { 2,   4,   7,   8,   6,   3,   5};

// ── Tabla 7 segmentos (A,B,C,D,E,F,G) ───────────────────
const bool SEG[10][7] = {
//  A  B  C  D  E  F  G
  { 1, 1, 1, 1, 1, 1, 0 },  // 0
  { 0, 1, 1, 0, 0, 0, 0 },  // 1
  { 1, 1, 0, 1, 1, 0, 1 },  // 2
  { 1, 1, 1, 1, 0, 0, 1 },  // 3
  { 0, 1, 1, 0, 0, 1, 1 },  // 4
  { 1, 0, 1, 1, 0, 1, 1 },  // 5
  { 1, 0, 1, 1, 1, 1, 1 },  // 6
  { 1, 1, 1, 0, 0, 0, 0 },  // 7
  { 1, 1, 1, 1, 1, 1, 1 },  // 8
  { 1, 1, 1, 1, 0, 1, 1 }   // 9
};

// ── Configuración de detección ───────────────────────────
const int UMBRAL_CM    = 60;    // distancia máxima para contar persona
const unsigned long COOLDOWN_MS = 2000; // ms entre detecciones válidas

int  contador        = 0;
bool objetoPresente  = false;
unsigned long ultimaDeteccion = 0;

// ── Funciones ────────────────────────────────────────────
float medirDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long dur = pulseIn(ECHO, HIGH, 30000); // timeout 30ms
  if (dur == 0) return 999;              // sin eco = sin objeto
  return dur * 0.034 / 2.0;
}

void mostrarDigito(int* pins, int digito) {
  for (int s = 0; s < 7; s++) {
    digitalWrite(pins[s], SEG[digito][s] ? HIGH : LOW);
  }
}

void mostrarNumero(int n) {
  n = constrain(n, 0, 99);
  mostrarDigito(pinsDecenas,  n / 10);
  mostrarDigito(pinsUnidades, n % 10);
}

// ── Setup ─────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  for (int i = 0; i < 7; i++) {
    pinMode(pinsDecenas[i],  OUTPUT);
    pinMode(pinsUnidades[i], OUTPUT);
  }

  mostrarNumero(0);
  Serial.println(0);  // estado inicial a Java
}

// ── Loop ──────────────────────────────────────────────────
void loop() {
  float dist = medirDistancia();
  unsigned long ahora = millis();

  if (dist < UMBRAL_CM) {
    // Objeto dentro del umbral
    if (!objetoPresente && (ahora - ultimaDeteccion > COOLDOWN_MS)) {
      contador++;
      objetoPresente   = true;
      ultimaDeteccion  = ahora;

      mostrarNumero(contador);
      Serial.println(contador);   // → Java
    }
  } else {
    // Canal despejado → permitir próxima detección
    objetoPresente = false;
  }

  delay(50); // muestreo cada 50ms
}