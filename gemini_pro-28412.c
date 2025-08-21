//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_BUFFER_SIZE 1024
#define REFRESH_RATE 1 // Seconds
#define ALARM_THRESHOLD 30 // Degrees Celsius

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH + 1];
    float temperature;
    bool is_active;
} sensor_t;

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int length;
} buffer_t;

int main() {
    // Initialize sensors
    sensor_t sensors[MAX_SENSORS];
    for (int i = 0; i < MAX_SENSORS; i++) {
        sprintf(sensors[i].name, "Sensor %d", i + 1);
        sensors[i].temperature = rand() % 50 + 1;
        sensors[i].is_active = true;
    }

    // Initialize buffer
    buffer_t buffer;
    buffer.length = 0;

    // Main loop
    while (true) {
        // Read sensor data
        for (int i = 0; i < MAX_SENSORS; i++) {
            if (sensors[i].is_active) {
                sensors[i].temperature = rand() % 50 + 1;
            }
        }

        // Check for alarms
        for (int i = 0; i < MAX_SENSORS; i++) {
            if (sensors[i].temperature > ALARM_THRESHOLD) {
                sprintf(buffer.buffer + buffer.length, "Alarm: Sensor %s reached a temperature of %.1f degrees Celsius.\n", sensors[i].name, sensors[i].temperature);
                buffer.length += strlen(buffer.buffer + buffer.length);
            }
        }

        // Print data
        printf("Current sensor data:\n");
        for (int i = 0; i < MAX_SENSORS; i++) {
            printf("%s: %.1f degrees Celsius\n", sensors[i].name, sensors[i].temperature);
        }

        // Print buffer
        if (buffer.length > 0) {
            printf("\n%s", buffer.buffer);
            buffer.length = 0;
        }

        // Sleep for refresh rate
        sleep(REFRESH_RATE);
    }

    return 0;
}