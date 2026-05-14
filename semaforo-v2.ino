#include <LiquidCrystal.h>
#include <Keypad.h>

#define LED_RED 12
#define LED_GREEN 13

LiquidCrystal lcd(10, 11, A0, A1, A2, A3);

// Keypad 4x4
const byte ROWS = 4;
const byte COLS = 4;

// Mapeamento visual baseado em S1 até S16
char keys[ROWS][COLS] = {
  {'1', '2', '3', '4'},   // S1 S2 S3 S4
  {'5', '6', '7', '8'},   // S5 S6 S7 S8
  {'9', 'A', 'B', 'C'},   // S9 S10 S11 S12
  {'P', 'U', 'S', 'R'}    // S13 S14 S15 S16
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

enum TimerState {
  STOPPED,
  RUNNING,
  PAUSED
};

enum SignalPhase {
  PHASE_RED,
  PHASE_GREEN
};

TimerState timerState = STOPPED;
SignalPhase currentPhase = PHASE_RED;

int redSeconds = 10;
int greenSeconds = 10;
int remainingSeconds = 0;

unsigned long lastTick = 0;

void setup() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  lcd.begin(16, 2);

  stopTimer();
  showInitialScreen();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    handleKey(key);
  }

  updateTimer();
}

void handleKey(char key) {
  switch (key) {
    case '3': // S3 - diminui verde
      adjustGreen(-5);
      break;

    case '4': // S4 - aumenta verde
      adjustGreen(5);
      break;

    case '7': // S7 - diminui vermelho
      adjustRed(-5);
      break;

    case '8': // S8 - aumenta vermelho
      adjustRed(5);
      break;

    case 'P': // S13 - Play
      playTimer();
      break;

    case 'U': // S14 - Pause
      pauseTimer();
      break;

    case 'S': // S15 - Stop
      stopTimer();
      showInitialScreen();
      break;

    case 'R': // S16 - Restart
      restartTimer();
      break;
  }
}

void playTimer() {
  if (timerState == STOPPED) {
    currentPhase = PHASE_RED;
    remainingSeconds = redSeconds;
    timerState = RUNNING;
    lastTick = millis();
    updateLights();
    showRunningScreen();
  } else if (timerState == PAUSED) {
    timerState = RUNNING;
    lastTick = millis();
    showRunningScreen();
  }
}

void pauseTimer() {
  if (timerState == RUNNING) {
    timerState = PAUSED;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PAUSADO");
    lcd.setCursor(0, 1);
    lcd.print(getPhaseName());
    lcd.print(" ");
    lcd.print(formatTime(remainingSeconds));
  }
}

void stopTimer() {
  timerState = STOPPED;
  currentPhase = PHASE_RED;
  remainingSeconds = redSeconds;

  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);
}

void restartTimer() {
  stopTimer();
  playTimer();
}

void updateTimer() {
  if (timerState != RUNNING) return;

  unsigned long now = millis();

  if (now - lastTick >= 1000) {
    lastTick = now;

    remainingSeconds--;

    if (remainingSeconds <= 0) {
      advancePhase();
    }

    showRunningScreen();
  }
}

void advancePhase() {
  if (currentPhase == PHASE_RED) {
    currentPhase = PHASE_GREEN;
    remainingSeconds = greenSeconds;
    updateLights();
  } else {
    stopTimer();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Ciclo encerrado");
    lcd.setCursor(0, 1);
    lcd.print("Aperte PLAY");
  }
}

void adjustRed(int amount) {
  redSeconds += amount;

  if (redSeconds < 5) {
    redSeconds = 5;
  }

  if (timerState == RUNNING && currentPhase == PHASE_RED) {
    remainingSeconds += amount;

    if (remainingSeconds <= 0) {
      advancePhase();
      return;
    }

    showRunningScreen();
  } else {
    showConfigScreen("Vermelho", redSeconds);
  }
}

void adjustGreen(int amount) {
  greenSeconds += amount;

  if (greenSeconds < 5) {
    greenSeconds = 5;
  }

  if (timerState == RUNNING && currentPhase == PHASE_GREEN) {
    remainingSeconds += amount;

    if (remainingSeconds <= 0) {
      advancePhase();
      return;
    }

    showRunningScreen();
  } else {
    showConfigScreen("Verde", greenSeconds);
  }
}

void updateLights() {
  if (timerState != RUNNING && timerState != PAUSED) {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, LOW);
    return;
  }

  if (currentPhase == PHASE_RED) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
  } else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
  }
}

void showInitialScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Semaforo MVP");
  lcd.setCursor(0, 1);
  lcd.print("PLAY inicia");
}

void showRunningScreen() {
  updateLights();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(getPhaseName());

  lcd.setCursor(0, 1);
  lcd.print("Tempo ");
  lcd.print(formatTime(remainingSeconds));
}

void showConfigScreen(String colorName, int seconds) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(colorName + ":");

  lcd.setCursor(0, 1);
  lcd.print(formatTime(seconds));
}

String getPhaseName() {
  if (currentPhase == PHASE_RED) {
    return "VERMELHO";
  }

  return "VERDE";
}

String formatTime(int totalSeconds) {
  if (totalSeconds < 60) {
    return String(totalSeconds) + " segundos";
  }

  int minutes = totalSeconds / 60;
  int seconds = totalSeconds % 60;

  String result = "";

  if (minutes < 10) result += "0";
  result += String(minutes);
  result += ":";

  if (seconds < 10) result += "0";
  result += String(seconds);

  return result;
}