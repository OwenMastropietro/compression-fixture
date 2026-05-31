#include "Controller.h"
#include "config.h"

#include <Wire.h>
#include <Stepper.h>
#include <HX711.h>
#include <LiquidCrystal_I2C.h>

#define DT  4
#define SCK 5

constexpr int   RUN_PIN              = A1;
constexpr int   COM_PIN              = A2;
constexpr int   LIMIT_PIN            = 7;
constexpr int   STEPS_PER_REVOLUTION = 200;
constexpr int   RUN_THRESHOLD        = 250;
constexpr float CALIBRATION_FACTOR   = ACTIVE_CALIBRATION.factor;
constexpr long  SCALE_OFFSET         = ACTIVE_CALIBRATION.offset;
constexpr int   MOTOR_DIRECTION      = ACTIVE_STATION.motorDirection;

HX711 scale;
LiquidCrystal_I2C lcd(0x27,20,4);
Stepper motor(STEPS_PER_REVOLUTION, 8, 9, 10, 11);

int   runSignal      = 0;
float targetForce    = 0.0f;
float currentForce   = 0.0f;
bool  homingComplete = false;

void performHoming();

void controllerSetup() {

  scale.begin(DT, SCK);  
  scale.set_scale(CALIBRATION_FACTOR);
  scale.set_offset(SCALE_OFFSET);
  scale.tare();

  motor.setSpeed(100);

  pinMode(RUN_PIN, INPUT);
  pinMode(COM_PIN, OUTPUT);
  pinMode(LIMIT_PIN, INPUT_PULLUP);

  lcd.backlight();
  lcd.init();

  Serial.begin(115200);

}

void controllerLoop() {
    if (!Serial.available()) {
        return;
    }

    targetForce = Serial.readString().toFloat();    

    scale.tare();

    lcd.setCursor(0, 0);
    lcd.print("TF: ");
    lcd.setCursor(4, 0);
    lcd.print(targetForce, 1);
  
    runSignal = analogRead(RUN_PIN);

    while (runSignal > RUN_THRESHOLD) {
        runSignal = analogRead(RUN_PIN);

        currentForce = scale.get_units() * 2.20462f;

        lcd.setCursor(0, 2);
        lcd.print("CF: ");
        lcd.setCursor(4, 2);
        lcd.print(currentForce, 1);

        if (currentForce < targetForce) {
            motor.step(MOTOR_DIRECTION * STEPS_PER_REVOLUTION);
        }

        if (currentForce > targetForce) {
            motor.step(-MOTOR_DIRECTION);
        }

        if (currentForce < targetForce + 0.2f) {
            motor.step(MOTOR_DIRECTION);
        }

        while (runSignal < RUN_THRESHOLD && currentForce > 0) {
            performHoming();
        }
    }
}

void performHoming() {
    currentForce = scale.get_units() * 2.20462f;

    lcd.setCursor(0, 0);
    lcd.print("CF: ");
    lcd.setCursor(4, 0);
    lcd.print(currentForce, 1);

    lcd.setCursor(0, 2);
    lcd.print("      ");

    lcd.setCursor(5, 2);
    lcd.print("Releasing");

    lcd.setCursor(15, 2);
    lcd.print("    ");

    lcd.setCursor(4, 3);
    lcd.print("Spring Force");


    while (digitalRead(LIMIT_PIN) == HIGH) {

        motor.step(-MOTOR_DIRECTION * 1000);

        currentForce = scale.get_units() * 2.20462f;

        lcd.setCursor(0, 0);
        lcd.print("CF: ");
        lcd.setCursor(4, 0);
        lcd.print(currentForce, 1);
    }

    homingComplete = true;

    analogWrite(COM_PIN, 255);

    lcd.clear();

    lcd.setCursor(3, 0);
    lcd.print("Test Completed");

    lcd.setCursor(1, 2);
    lcd.print("Press Reset Button");

    abort(); 
}
