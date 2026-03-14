// Ultrasonic Sensor HC-SR04 and ESP32 Example

const int trigPin = 18;
const int echoPin = 19;
const int buzzPin = 14;
const int ledPin = 25;

const int trig2Pin = 21;
const int echo2Pin = 22;
const int buzz2Pin = 27;


long duration;
long duration2;
int distance;
int distance2;
int previous = 0;
int previous2 = 0;
int closing = 0;
int closing2 = 0;
int readings = 0;
int readings2 = 0;


void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(trig2Pin, OUTPUT);
  pinMode(echo2Pin, INPUT);
  pinMode(buzz2pin,OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  digitalWrite(trig2Pin, LOW);
  delayMicroseconds(2);

  // Trigger the ultrasonic pulse
  digitalWrite(trigPin, HIGH);
  digitalWrite(trig2Pin, HIGH);
  delayMicroseconds(20);  // 10 microseconds is enough
  digitalWrite(trigPin, LOW);
  digitalWrite(trig2Pin, LOW);

  // Read the echo time
  duration = pulseIn(echoPin, HIGH);
  duration2 = pulseIn(echo2Pin,HIGH)
  // Calculate distance (cm)
  distance = duration * 0.034 / 2;
  distance2 = duration2 * 0.034/ 2;


  // Store distance in the array
  if (distance < 600){readings1 ++;} or (distance2 < 600) {readings2 ++;}
    
    //digitalWrite(ledPin, HIGH);
    //Serial.println("LED1-ON");
    //delay(20);
    //digitalWrite(ledPin, LOW);
    Serial.println(distance);
    Serial.println(distance2);
    if (distance < previous) {closing ++;}
    previous = distance;
  

  if (readings == 3) {
    readings = 0;
    if (closing >= 2){digitalWrite(buzzPin, HIGH);
    delay(200);
    digitalWrite(buzzPin, LOW);
    delay(300);
    digitalWrite(buzzPin, HIGH);
    delay(200);
    digitalWrite(buzzPin, LOW);
    delay(300);
    digitalWrite(buzzPin, HIGH);
    delay(200);
    digitalWrite(buzzPin, LOW);
    delay(300);
    digitalWrite(buzzPin, HIGH);
    delay(200);
    digitalWrite(buzzPin, LOW);
    delay(300);
          Serial.println("LED-ON");
          delay(20000);
    }
    else {digitalWrite(buzzPin, LOW);
          Serial.println("LED-OFF");}
    closing = 0;
  }
  delay(70);
}
