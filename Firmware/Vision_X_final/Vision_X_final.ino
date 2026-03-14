#include <TinyGPS++.h>
#include <HardwareSerial.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h> // Required for mutex

#define TRIG_PIN1 18
#define ECHO_PIN1 19
#define BULB1_PIN 13



#define TRIG_PIN2 21
#define ECHO_PIN2 22
#define BULB2_PIN 27

#define GPS_RX 16  // GPS TX to ESP32 RX2
#define GPS_TX 17  // GPS RX to ESP32 TX2

TinyGPSPlus gps;
HardwareSerial GPSSerial(2); // Use Serial2 for GPS

// Declare a mutex for protecting shared GPS data
SemaphoreHandle_t xGpsMutex;
volatile double currentSpeed_kmph = 0.0; // Use volatile for shared variables

TaskHandle_t TaskUS1;
TaskHandle_t TaskUS2;
TaskHandle_t TaskGPS; // Handle for the new GPS task

long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(20);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  float distance = duration * 0.034 / 2;
  return (long)distance; // Return as long as originally defined
}

// Function for other tasks to get the current speed safely
double getSafeSpeed() {
  double speed = 0.0;
  if (xGpsMutex != NULL) { // Ensure mutex is initialized
    // Attempt to take the mutex, wait indefinitely if not available
    if (xSemaphoreTake(xGpsMutex, portMAX_DELAY) == pdTRUE) {
      speed = currentSpeed_kmph;
      xSemaphoreGive(xGpsMutex); // Release mutex
    }
  }
  return speed;
}

// Dedicated GPS Task
void gpsTask(void *pvParameters) {
  for (;;) {
    // Read and encode GPS data while available
    while (GPSSerial.available()) {
      if (gps.encode(GPSSerial.read())) {
        // A new NMEA sentence has been fully processed
        if (gps.speed.isValid()) {
          // Acquire mutex before writing to shared data
          if (xSemaphoreTake(xGpsMutex, portMAX_DELAY) == pdTRUE) {
            currentSpeed_kmph = gps.speed.kmph();
            xSemaphoreGive(xGpsMutex); // Release mutex
          }
        }
      }
    }

    // Add a small delay to prevent this task from hogging the CPU
    // if there's always data available, or to allow other tasks to run
    // if there's no data. Adjust this delay based on how frequently you
    // expect new GPS data and how responsive other tasks need to be.
    vTaskDelay(pdMS_TO_TICKS(2000)); // Check for new GPS data every 50ms
  }
}

void TaskSensor1(void *pvParameters) {
  bool inCooldown = false;
  unsigned long cooldownStart = 0;
  int previous1 = 0;
  int closing1 = 0;
  int readings1 = 0;

  for (;;) {
    double speed = getSafeSpeed(); // Get speed safely from the shared variable

    // Check if GPS data is valid and speed is above threshold
    // TinyGPS++'s speed.isValid() ensures we have a valid fix for speed
    if (speed >= 0.0) { // Also check gps.speed.isValid() for robustness
      //Serial.print("Sensor 1 - Speed: ");
      //Serial.print(speed);
      //Serial.println(" KMPH");

      if (!inCooldown) {
        long distance1 = getDistance(TRIG_PIN1, ECHO_PIN1);

        if (distance1 < 400 && distance1 > 0) {
          readings1++;
          Serial.print("distance1: ");
          Serial.println(distance1);
          if (distance1 - previous1 < -5) { // Check for decreasing distance
            closing1++;
          }
          previous1 = distance1;
        }

        if (readings1 == 5) { // After 5 readings, evaluate
          previous1 = 0;      // Reset previous for next cycle
          readings1 = 0;      // Reset readings counter

          if (closing1 >= 2) { // If at least 2 readings showed closing
            digitalWrite(BULB1_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(200));
            digitalWrite(BULB1_PIN, LOW);
            vTaskDelay(pdMS_TO_TICKS(300));
            digitalWrite(BULB1_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(200));
            digitalWrite(BULB1_PIN, LOW);

            Serial.println("LED1-ON - Object Detected");
            cooldownStart = millis(); // Start cooldown timer
            inCooldown = true;
          } else {
            digitalWrite(BULB1_PIN, LOW);
            // Serial.println("LED1-OFF - No significant closing");
          }
          closing1 = 0; // Reset closing counter for the next evaluation block
        }
      } else { // In cooldown period
        if (millis() - cooldownStart >= 10000) { // 10-second cooldown
          inCooldown = false;
          Serial.println("Sensor 1 - Cooldown ended");
        }
      }
    } else { // Speed is 15.0 or less, or GPS speed data is not valid
      digitalWrite(BULB1_PIN, LOW);
      Serial.print("Sensor 1 In Traffic/No GPS fix. Speed: ");
      Serial.print(speed);
      Serial.println(" KMPH");
    }

    // Always delay at the end of the loop to yield to other tasks
    vTaskDelay(pdMS_TO_TICKS(100)); // Sample ultrasonic every 100ms
  }
}

void TaskSensor2(void *pvParameters) {
  
  bool inCooldown = false;
  unsigned long cooldownStart = 0;
  int previous2 = 0;
  int closing2 = 0;
  int readings2 = 0;

  for (;;) {
    double speed = getSafeSpeed(); // Get speed safely from the shared variable

    // Check if GPS data is valid and speed is above threshold
    if (speed >= 0.0) {
      //Serial.print("Sensor 2 - Speed: ");
      //Serial.print(speed);
      //Serial.println(" KMPH");

      if (!inCooldown) {
        long distance2 = getDistance(TRIG_PIN2, ECHO_PIN2);

        if (distance2 < 400 && distance2 > 0) {
          readings2++;
          Serial.print("distance2: ");
          Serial.println(distance2);
          if (distance2 - previous2 < -5) { // Check for decreasing distance
            closing2++;
          }
          previous2 = distance2;
        }

        if (readings2 == 8) { // After 5 readings, evaluate
          previous2 = 0;
          readings2 = 0;

          if (closing2 >= 4) { // If at least 2 readings showed closing
            digitalWrite(BULB2_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(200));
            digitalWrite(BULB2_PIN, LOW);
            vTaskDelay(pdMS_TO_TICKS(300));
            digitalWrite(BULB2_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(200));
            digitalWrite(BULB2_PIN, LOW);

            Serial.println("LED2-ON - Object Detected");
            cooldownStart = millis();
            inCooldown = true;
          } else {
            digitalWrite(BULB2_PIN, LOW);
            // Serial.println("LED2-OFF - No significant closing");
          }
          closing2 = 0;
        }
      } else { // In cooldown period
        if (millis() - cooldownStart >= 10000) { // 10-second cooldown
          inCooldown = false;
          Serial.println("Sensor 2 - Cooldown ended");
        }
      }
    } else { // Speed is 15.0 or less, or GPS speed data is not valid
      digitalWrite(BULB2_PIN, LOW);
      Serial.print("Sensor 2 In Traffic/No GPS fix. Speed: ");
      Serial.print(speed);
      Serial.println(" KMPH");
    }

    vTaskDelay(pdMS_TO_TICKS(100)); // Sample ultrasonic every 100ms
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

  // Initialize LEDs to LOW
  digitalWrite(BULB1_PIN, LOW);
  digitalWrite(BULB2_PIN, LOW);

  GPSSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX); // Start Serial2 for GPS

  // Create the mutex for GPS data
  xGpsMutex = xSemaphoreCreateMutex();
  if (xGpsMutex == NULL) {
    Serial.println("Error: Failed to create GPS mutex. HALTING.");
    while (true); // Halt if mutex creation fails (critical error)
  }

  // Create the dedicated GPS task
  // Higher priority (2) than sensor tasks (1), larger stack size (3000) for TinyGPS++
  xTaskCreatePinnedToCore(gpsTask, "GPS Task", 3000, NULL, 2, &TaskGPS, 0); // Pin to Core 0

  // Create sensor tasks
  xTaskCreatePinnedToCore(TaskSensor1, "Ultrasonic 1", 2000, NULL, 1, &TaskUS1, 0); // Pin to Core 0
  xTaskCreatePinnedToCore(TaskSensor2, "Ultrasonic 2", 2000, NULL, 1, &TaskUS2, 1); // Pin to Core 1

  Serial.println("Setup complete. Starting tasks...");
}

void loop() {
  // Main loop empty as FreeRTOS tasks handle everything
  vTaskDelete(NULL); // Delete the loop task itself to free up resources
}
