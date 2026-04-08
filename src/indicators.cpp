// indicators.cpp
#include "indicators.h"
#include "config.h"
#include "status.h"
#include "Motor.h"
#include <Arduino.h>
/* ================= OLED ================= */
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(OLED_W, OLED_H, &Wire);

static const char *irDirectionSymbol(uint8_t bits);

static void setRGB(bool r, bool g, bool b)
{
  digitalWrite(LED_R_PIN, r ? HIGH : LOW);
  digitalWrite(LED_G_PIN, g ? HIGH : LOW);
  digitalWrite(LED_B_PIN, b ? HIGH : LOW);
}

static void buzzerOn() { digitalWrite(BUZZER_PIN, HIGH); }
static void buzzerOff() { digitalWrite(BUZZER_PIN, LOW); }

// INIT

void initIndicators()
{

  pinMode(LED_R_PIN, OUTPUT);
  pinMode(LED_G_PIN, OUTPUT);
  pinMode(LED_B_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN_1, INPUT_PULLUP);

  setRGB(false, false, false);
  buzzerOff();

  // OLED

  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(F("RoboAthlit"));
  display.println(F("Booting..."));
  display.display();
}

void updateIndicators()
{

  SystemMode Mode = getSystemMode();

  switch (Mode)
  {
  case BOOTING:
    indicateBooting();
    break;

  case READY:
    indicateReady();
    break;

  case RUNNING:
    indicateRunning();
    break;

  case FINISHED:
    indicateFinish();
    break;
  }
}

void indicateBooting()
{

  setRGB(false, true, true);
}

void indicateReady()
{

  static bool buzzerDone = false;
  static uint32_t buzzerStart = 0;

  /* ---------- ONE-TIME BUZZER ---------- */
  if (!buzzerDone)
  {
    buzzerOn();
    buzzerStart = millis();
    buzzerDone = true;
  }

  if (buzzerStart != 0 && millis() - buzzerStart >= 80)
  {
    buzzerOff();
    buzzerStart = 0;
  }

  /* ---------- CONTINUOUS LED BLINK ---------- */
  static uint32_t lastToggle = 0;
  static bool ledState = false;

  if (millis() - lastToggle >= 300)
  {
    lastToggle = millis();
    ledState = !ledState;
    setRGB(false, ledState, ledState);
  }
}

void indicateError()
{
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(F("RoboAthlit"));
  display.println(F("calerror..."));
  display.display();
  for (int i = 0; i < 3; i++)
  {
    setRGB(true, false, false);
    buzzerOn();
    delay(200);
    buzzerOff();
    delay(200);
  }
}

void indicateRunning()
{

  static uint32_t lastTick = 0;
  if (millis() - lastTick < 100)
    return; // refresh limit
  lastTick = millis();

  /* -------- Last drawn cache -------- */
  static uint8_t lastIrBits = 0xFF;
  static Behavior lastBehavior = SEARCHING;
  static LineSide lastSide = SIDE_UNKNOWN;

  /* -------- Current system state -------- */
  uint8_t ir = getIRBits();
  Behavior beh = getBehavior();
  LineSide side = getLastLineSide();

  /* -------- Change detection -------- */
  if (ir == lastIrBits &&
      beh == lastBehavior &&
      side == lastSide)
  {
    return; // 🔒 NOTHING CHANGED → no redraw
  }

  /* -------- OLED redraw -------- */
  display.clearDisplay();
  display.setCursor(0, 0);

  // IR bits (7-bit)
  display.print(irDirectionSymbol(ir));
  display.print(" ");

  for (int i = 6; i >= 0; i--)
  {
    display.print((ir >> i) & 0x01);
  }

  display.print(" ");
  display.println(irDirectionSymbol(ir));

  // System mode (always RUNNING here)
  display.println(F("MODE: RUNNING"));

  // Behavior
  display.print(F("BEH: "));
  switch (beh)
  {
  case FOLLOWING:
    display.println(F("FOLLOW"));
    break;
  case CENTERING:
    display.println(F("CENTER"));
    break;
  case SEARCHING:
    display.println(F("SEARCH"));
    break;
  case STOP:
    display.println(F("STOP"));
    break;
  }

  display.display();

  /* -------- Save last drawn state -------- */
  lastIrBits = ir;
  lastBehavior = beh;
  lastSide = side;
}

static const char *irDirectionSymbol(uint8_t bits)
{

  // Count left / center / right
  uint8_t left = ((bits >> 4) & 0x07); // sensors 0–2
  uint8_t mid = ((bits >> 3) & 0x01);  // sensor 3
  uint8_t right = (bits & 0x07);       // sensors 4–6

  if (left && !right && !mid)
    return "<<";
  if (left && !right)
    return "< ";
  if (right && !left && !mid)
    return ">>";
  if (right && !left)
    return "> ";
  if (mid && !left && !right)
    return "^^";

  // Partial center cases
  if (mid && left)
    return "^ ";
  if (mid && right)
    return "^ ";

  return "??";
}

void indicateFinish()
{

  static bool initialized = false;
  static uint32_t buzzerStart = 0;

  /* ---------- ONE-TIME ACTIONS ---------- */
  if (!initialized)
  {

    // One-time beep
    buzzerOn();
    buzzerStart = millis();

    /* ----- Calculate finish time ----- */
    uint32_t elapsedMs = millis() - runStartTime;
    uint16_t minutes = elapsedMs / 60000;
    uint8_t seconds = (elapsedMs / 1000) % 60;

    /* ----- OLED RESULT SCREEN (DRAW ONCE) ----- */
    display.clearDisplay();
    display.setCursor(0, 0);

    display.println(F("=== FINISHED ==="));
    display.println();

    display.print(F("Completion Time: "));
    if (minutes < 10)
      display.print('0');
    display.print(minutes);
    display.print(':');
    if (seconds < 10)
      display.print('0');
    display.println(seconds);

    display.println();
    display.println(F("Well Done"));

    display.display();

    initialized = true;
  }

  /* ---------- BUZZER OFF ---------- */
  if (buzzerStart != 0 && millis() - buzzerStart >= 200)
  {
    buzzerOff();
    buzzerStart = 0;
  }

  /* ---------- CONTINUOUS RED LED BLINK ---------- */
  static uint32_t lastBlink = 0;
  static bool ledState = false;

  if (millis() - lastBlink >= 300)
  {
    lastBlink = millis();
    ledState = !ledState;
    setRGB(ledState, false, false); // RED blink
  }
}
