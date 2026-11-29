#define BLYNK_AUTH_TOKEN "Eju0VF59WraViAxNWkLCbXPnl1hdio18"
#define BLYNK_TEMPLATE_ID "TMPL3SQ7SjaTv"
#define BLYNK_TEMPLATE_NAME "iotsmartwastebin"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Servo.h>

// =====================================================
// WIFI
// =====================================================

char ssid[] = "MUHAMMEDKAIF";
char pass[] = "1234512345";

// =====================================================
// PIN CONNECTIONS
// Generic ESP8266 Module
// =====================================================

// Person detection HC-SR04
#define PERSON_TRIG 14   // D5
#define PERSON_ECHO 12   // D6

// Servo
#define SERVO_PIN 4      // D2

// Waste level HC-SR04
#define WASTE_TRIG 5     // D1
#define WASTE_ECHO 16    // D0

// Crusher relay
#define CRUSHER_RELAY 13 // D7


// =====================================================
// SERVO
// =====================================================

Servo lidServo;

const int LID_CLOSED_ANGLE = 0;
const int LID_OPEN_ANGLE   = 90;


// =====================================================
// PERSON DETECTION
// =====================================================

const float PERSON_DISTANCE = 20.0;

bool lidOpen = false;

unsigned long lidOpenedTime = 0;

const unsigned long LID_OPEN_TIME = 3000;


// =====================================================
// WASTE LEVEL
// =====================================================

// CHANGE THESE TO YOUR ACTUAL BIN MEASUREMENTS

const float EMPTY_DISTANCE = 45.0;  // Empty bin distance
const float FULL_DISTANCE  = 5.0;   // 100% level


// =====================================================
// CRUSHER
// =====================================================

const int CRUSHER_ON  = HIGH;
const int CRUSHER_OFF = LOW;

bool crusherRunning = false;

unsigned long crusherStartTime = 0;

const unsigned long CRUSHER_TIME = 8000;


// =====================================================
// ALERT CONTROL
// =====================================================

bool fullAlertSent = false;


// =====================================================
// BLYNK TIMER
// =====================================================

BlynkTimer timer;


// =====================================================
// ULTRASONIC FUNCTION
// =====================================================

float readUltrasonic(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}


// =====================================================
// OPEN LID
// =====================================================

void openLid()
{
  if (!lidOpen)
  {
    Serial.println("PERSON DETECTED");
    Serial.println("Opening lid...");

    lidServo.write(LID_OPEN_ANGLE);

    lidOpen = true;

    lidOpenedTime = millis();

    Blynk.virtualWrite(V1, 1);
  }
}


// =====================================================
// CLOSE LID
// =====================================================

void closeLid()
{
  if (lidOpen)
  {
    Serial.println("Closing lid...");

    lidServo.write(LID_CLOSED_ANGLE);

    lidOpen = false;

    Blynk.virtualWrite(V1, 0);
  }
}


// =====================================================
// PERSON DETECTION
// =====================================================

void checkPerson()
{
  float distance = readUltrasonic(PERSON_TRIG, PERSON_ECHO);

  if (distance < 0)
  {
    return;
  }

  Serial.print("Person distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 2 && distance <= PERSON_DISTANCE)
  {
    openLid();
  }

  // Close after 3 seconds
  if (lidOpen)
  {
    if (millis() - lidOpenedTime >= LID_OPEN_TIME)
    {
      closeLid();
    }
  }
}


// =====================================================
// WASTE LEVEL CALCULATION
// =====================================================

float calculateWastePercentage(float distance)
{
  float percentage =
    ((EMPTY_DISTANCE - distance) /
    (EMPTY_DISTANCE - FULL_DISTANCE)) * 100.0;

  percentage = constrain(percentage, 0, 100);

  return percentage;
}


// =====================================================
// SEND WASTE DATA TO BLYNK
// =====================================================

void checkWasteLevel()
{
  float distance = readUltrasonic(WASTE_TRIG, WASTE_ECHO);

  if (distance < 0)
  {
    Serial.println("Waste sensor error");
    return;
  }

  float wastePercent = calculateWastePercentage(distance);

  Serial.println("--------------------------------");
  Serial.print("Waste distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Waste level: ");
  Serial.print(wastePercent);
  Serial.println("%");


  // Send to Blynk
  Blynk.virtualWrite(V0, (int)wastePercent);
  Blynk.virtualWrite(V3, distance);


  // =================================================
  // FULL CONDITION
  // =================================================

  if (wastePercent >= 80)
  {
    Blynk.virtualWrite(V4, "FULL");

    Serial.println("STATUS: FULL");


    // Send notification only once
    if (!fullAlertSent)
    {
      Serial.println("Sending Blynk notification...");

      Blynk.logEvent(
        "bin_full",
        "Smart Waste Bin has reached 80% capacity."
      );

      fullAlertSent = true;
    }


    // Start crusher
    if (!crusherRunning)
    {
      startCrusher();
    }
  }

  else
  {
    Blynk.virtualWrite(V4, "NORMAL");

    Serial.println("STATUS: NORMAL");


    // Reset alert when level comes below 75%
    if (wastePercent < 75)
    {
      fullAlertSent = false;
    }
  }
}


// =====================================================
// START CRUSHER
// =====================================================

void startCrusher()
{
  if (crusherRunning)
  {
    return;
  }

  Serial.println("================================");
  Serial.println("CRUSHER STARTING");
  Serial.println("================================");

  digitalWrite(CRUSHER_RELAY, CRUSHER_ON);

  crusherRunning = true;

  crusherStartTime = millis();

  Blynk.virtualWrite(V2, 1);
}


// =====================================================
// STOP CRUSHER
// =====================================================

void stopCrusher()
{
  if (!crusherRunning)
  {
    return;
  }

  Serial.println("Crusher stopping...");

  digitalWrite(CRUSHER_RELAY, CRUSHER_OFF);

  crusherRunning = false;

  Blynk.virtualWrite(V2, 0);

  Serial.println("Crusher OFF");
}


// =====================================================
// CRUSHER TIMER
// =====================================================

void checkCrusher()
{
  if (crusherRunning)
  {
    if (millis() - crusherStartTime >= CRUSHER_TIME)
    {
      stopCrusher();

      Serial.println("Crusher cycle completed.");

      // Re-check waste level after crushing
      checkWasteLevel();
    }
  }
}


// =====================================================
// SETUP
// =====================================================

void setup()
{
  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("SMART MUNICIPAL WASTE BIN");
  Serial.println("================================");


  // Person sensor
  pinMode(PERSON_TRIG, OUTPUT);
  pinMode(PERSON_ECHO, INPUT);


  // Waste sensor
  pinMode(WASTE_TRIG, OUTPUT);
  pinMode(WASTE_ECHO, INPUT);


  // Crusher relay
  pinMode(CRUSHER_RELAY, OUTPUT);

  // Keep crusher OFF at startup
  digitalWrite(CRUSHER_RELAY, CRUSHER_OFF);


  // Servo
  lidServo.attach(SERVO_PIN);

  lidServo.write(LID_CLOSED_ANGLE);


  // Blynk
  Serial.println("Connecting to Blynk...");

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );


  // Initial Blynk values
  Blynk.virtualWrite(V1, 0);
  Blynk.virtualWrite(V2, 0);
  Blynk.virtualWrite(V4, "NORMAL");


  // Person sensor check every 250ms
  timer.setInterval(250L, checkPerson);


  // Waste level check every 2 seconds
  timer.setInterval(2000L, checkWasteLevel);


  // Crusher timer check every 200ms
  timer.setInterval(200L, checkCrusher);


  Serial.println("SYSTEM READY");
}


// =====================================================
// LOOP
// =====================================================

void loop()
{
  Blynk.run();

  timer.run();
}