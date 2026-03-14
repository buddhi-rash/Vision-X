#define TRIG_PIN1 18
#define ECHO_PIN1 19
#define BULB1_PIN 13

#define TRIG_PIN2 21
#define ECHO_PIN2 22
#define BULB2_PIN 27

TaskHandle_t TaskUS1;
TaskHandle_t TaskUS2;

long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  float distance = duration * 0.034 / 2;
  return distance;
}

void TaskSensor1(void *pvParameters) {
  bool inCooldown = false;
  unsigned long cooldownStart = 0;
  int previous1 = 0
  int closing1 = 0
  int reading1 = 0

  for (;;) {
    if (!inCooldown) {
      long distance1 = getDistance(TRIG_PIN1, ECHO_PIN1);

      

      if (distance1 < 400) {
        readings1 ++;
        Serial.println(distance1);
        if (distance1-previous1 < -10) {closing1 ++;}
          previous1 = distance1;
      }
      if (readings1 == 5) {
        previous1 = 0;
        readings1 = 0;
        if (closing1 >= 2){
          digitalWrite(BULB1_PIN, HIGH);
          delay(200);
          digitalWrite(BULB1_PIN, LOW);
          delay(300);
          digitalWrite(BULB1_PIN, HIGH);
          delay(200);
          digitalWrite(BULB1_PIN, LOW);
          
        
          Serial.println("LED1-ON");
          closing1 = 0;
          // Start cooldown
          cooldownStart = millis();
          inCooldown = true;
        }
        else {digitalWrite(BULB1_PIN, LOW);
              Serial.println("LED1-OFF");}
        closing = 0;
    }
          vTaskDelay(200 / portTICK_PERIOD_MS); // small visible flash
        }
        
        

      }
    } else {
      if (millis() - cooldownStart >= 10000) {
        inCooldown = false; // Cooldown ended
      }
    }

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void TaskSensor2(void *pvParameters) {
  bool inCooldown = false;
  unsigned long cooldownStart = 0;
  int previous2 = 0
  int closing2 = 0
  int reading = 0


  for (;;) {
    if (!inCooldown) {
      long distance2 = getDistance(TRIG_PIN2, ECHO_PIN2);

      if (distance2 < 400) {
        readings2 ++;
        Serial.println(distance2);
        if (distance2-previous2 < -10) {closing2 ++;}
          previous2 = distance2;
      }
      if (readings2 == 5) {
        previous2 = 0;
        readings2 = 0;
        if (closing2 >= 2){
          digitalWrite(BULB2_PIN, HIGH);
          delay(200);
          digitalWrite(BULB2_PIN, LOW);
          delay(300);
          digitalWrite(BULB2_PIN, HIGH);
          delay(200);
          digitalWrite(BULB2_PIN, LOW);
          
        
          Serial.println("LED2-ON");
          closing2 = 0;
          // Start cooldown
          cooldownStart = millis();
          inCooldown = true;
        }
        else {digitalWrite(BULB2_PIN, LOW);
              Serial.println("LED2-OFF");}
        closing = 0;
    }
    } else {
      if (millis() - cooldownStart >= 10000) {
        inCooldown = false;
      }
    }

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN1, OUTPUT);
  pinMode(ECHO_PIN1, INPUT);
  pinMode(BULB1_PIN, OUTPUT);

  pinMode(TRIG_PIN2, OUTPUT);
  pinMode(ECHO_PIN2, INPUT);
  pinMode(BULB2_PIN, OUTPUT);

  
}

void loop() {
  xTaskCreatePinnedToCore(TaskSensor1, "Ultrasonic 1", 2000, NULL, 1, &TaskUS1, 0);
  xTaskCreatePinnedToCore(TaskSensor2, "Ultrasonic 2", 2000, NULL, 1, &TaskUS2, 1);
}
