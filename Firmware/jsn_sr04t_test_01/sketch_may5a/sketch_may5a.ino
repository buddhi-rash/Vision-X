// Ultrasonic Sensor HC-SR04 and ESP32 Example

const int trigPin = 4;
const int echoPin = 18;
const int ledPin = 27;

long duration;
int distance;
int dist_array[5];
float avg_array[8];
int t = 0;
int n = 0;
bool array_full = false;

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
  delayMicroseconds(10);  // 10 microseconds is enough
  digitalWrite(trigPin, LOW);

  // Read the echo time
  duration = pulseIn(echoPin, HIGH);
  // Calculate distance (cm)
  distance = duration * 0.034 / 2;

  // Store distance in the array
  if (distance < 500) {
    dist_array[t] = distance;
    t++;
  }

  if (t >= 5) {
    t = 0;
    array_full = true;
  }

  // Calculate average only when we have 10 samples
  if (array_full) {
    long total = 0;
    for (int i = 0; i < 5; i++) {
      total += dist_array[i];
    }
    float avg_distance = total / 5.0;

    if (avg_distance < 500) {
      Serial.print("Average Distance: ");
      Serial.println(avg_distance);
      avg_array[n] = avg_distance;
      n++;
      if (n >= 8) {
        n = 0;
        int p = 0;
        for (int m = 0; m < 7; m++) {
          if (avg_array[m] > avg_array[m + 1]) {
            p = p + 1;
          }
        }
        if (p > 5) {
          digitalWrite(ledPin, HIGH);
          Serial.println("LED-ON");
        } else {
          digitalWrite(ledPin, LOW);
          Serial.println("LED-OFF");
        }
      }
    }
  }

  delay(100);
}
