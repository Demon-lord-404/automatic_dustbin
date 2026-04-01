#include <Servo.h>

#define TRIG_PIN 9   // Trig pin of ultrasonic sensor
#define ECHO_PIN 10  // Echo pin of ultrasonic sensor
#define SERVO_PIN 6  // Servo motor pin

Servo servo;

void setup() {
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    servo.attach(SERVO_PIN);
    servo.write(0);  // Close the lid initially
    Serial.begin(9600);
}

long getDistance() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH);
    long distance = duration * 0.034 / 2; // Convert time to distance in cm
    return distance;
}

void loop() {
    long distance = getDistance();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance > 0 && distance < 5) { // If object is detected within 20 cm
        servo.write(130);  // Open the lid
        delay(3000);  // Keep the lid open for 3 seconds
    } else {
        servo.write(0);  // Close the lid
    }

    delay(500);
}
