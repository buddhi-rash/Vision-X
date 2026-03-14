// Ultrasonic Sensor HC-SR04 and ESP32 Example

const int trigPin = 4;
const int echoPin = 18;
const int ledPin = 27;

long duration;
int distance;
int previous = 0;
int closing = 0;
int readings = 0;


void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Trigger the ultrasonic pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(20);  // 10 microseconds is enough
  digitalWrite(trigPin, LOW);

  // Read the echo time
  duration = pulseIn(echoPin, HIGH);
  // Calculate distance (cm)
  distance = duration * 0.034 / 2;


  // Store distance in the array
  if (distance < 500) {
    readings ++;
    Serial.println(distance);
    if (distance < previous) {closing ++;}
    previous = distance;
  }

  if (readings == 20) {
    readings = 0;
    if (closing >= 12){digitalWrite(ledPin, HIGH);
          Serial.println("LED-ON");}
    else {digitalWrite(ledPin, LOW);
          Serial.println("LED-OFF");}
    closing = 0;
  }
  
    
  

  delay(100);
}
