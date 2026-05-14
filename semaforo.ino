#define LED_RED 8
#define LED_GREEN 9
#define BUTTON_START 2
#define BUZZER 6

const int WAIT_SECONDS = 10;

bool isRunning = false;

void setup() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(BUTTON_START, INPUT_PULLUP);

  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);

  Serial.begin(9600);
  Serial.println("Semaforo Sensorial MVP iniciado.");
}

void loop() {
  if (!isRunning && digitalRead(BUTTON_START) == LOW) {
    delay(200); // debounce simples
    runTrafficLightCycle();
  }
}

void runTrafficLightCycle() {
  isRunning = true;

  Serial.println("ESPERE");

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);

  for (int i = WAIT_SECONDS; i > 0; i--) {
    Serial.print("Faltam ");
    Serial.print(i);
    Serial.println(" segundos");
    delay(1000);
  }

  Serial.println("PODE IR");

  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);

  successBeep();

  delay(5000);

  digitalWrite(LED_GREEN, LOW);

  Serial.println("Ciclo finalizado. Aperte o botao para iniciar novamente.");

  isRunning = false;
}

void successBeep() {
  tone(BUZZER, 1000, 200);
  delay(250);
  tone(BUZZER, 1400, 200);
  delay(250);
  noTone(BUZZER);
}