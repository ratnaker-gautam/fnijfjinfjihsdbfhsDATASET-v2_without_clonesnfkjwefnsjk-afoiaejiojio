//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_THRESHOLD 50

// Define the structure for each temperature sensor
typedef struct {
    int id;
    float temp;
} TempSensor;

// Function to initialize the temperature sensors
void initTempSensors(TempSensor* sensors) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].temp = 0;
    }
}

// Function to read the temperature from each sensor
void readTempSensors(TempSensor* sensors) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        sensors[i].temp = rand() % 100; // Simulate random temperature readings
    }
}

// Function to print the temperature readings
void printTempReadings(TempSensor* sensors) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        printf("Sensor %d: %.2f C\n", sensors[i].id, sensors[i].temp);
    }
}

// Function to check if any sensors exceed the temperature threshold
int checkTempThreshold(TempSensor* sensors) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        if (sensors[i].temp > TEMP_THRESHOLD) {
            return 1; // At least one sensor exceeds the threshold
        }
    }
    return 0; // No sensors exceed the threshold
}

int main() {
    TempSensor sensors[MAX_TEMP_SENSORS]; // Define the temperature sensors
    initTempSensors(sensors); // Initialize the temperature sensors
    readTempSensors(sensors); // Read the temperature from each sensor
    printTempReadings(sensors); // Print the temperature readings
    int thresholdExceeded = checkTempThreshold(sensors); // Check if any sensors exceed the temperature threshold
    if (thresholdExceeded) {
        printf("WARNING: At least one sensor exceeds the temperature threshold of %.2f C\n", TEMP_THRESHOLD);
    } else {
        printf("All sensors are within the temperature threshold of %.2f C\n", TEMP_THRESHOLD);
    }
    return 0;
}