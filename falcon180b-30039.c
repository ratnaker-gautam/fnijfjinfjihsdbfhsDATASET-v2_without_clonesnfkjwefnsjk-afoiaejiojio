//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SENSORS 10

typedef struct {
    char name[50];
    float temp;
    float threshold;
    bool alarm;
} Sensor;

Sensor sensors[MAX_SENSORS];
int numSensors = 0;

void addSensor(char *name, float temp, float threshold) {
    if (numSensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[numSensors].name, name);
    sensors[numSensors].temp = temp;
    sensors[numSensors].threshold = threshold;
    sensors[numSensors].alarm = false;

    numSensors++;
}

void removeSensor(int index) {
    if (index >= 0 && index < numSensors) {
        numSensors--;
        for (int i = index; i < numSensors; i++) {
            strcpy(sensors[i].name, sensors[i+1].name);
            sensors[i].temp = sensors[i+1].temp;
            sensors[i].threshold = sensors[i+1].threshold;
            sensors[i].alarm = sensors[i+1].alarm;
        }
    } else {
        printf("Error: Invalid sensor index.\n");
    }
}

void printSensors() {
    printf("Sensors:\n");
    for (int i = 0; i < numSensors; i++) {
        printf("%s - %.2f°C (Threshold: %.2f°C)\n", sensors[i].name, sensors[i].temp, sensors[i].threshold);
    }
}

void checkTemperatures() {
    time_t now = time(NULL);
    struct tm *currentTime = localtime(&now);
    char timeStr[20];
    strftime(timeStr, 20, "%H:%M:%S", currentTime);

    printf("\n%s - Temperature Check:\n", timeStr);

    for (int i = 0; i < numSensors; i++) {
        if (sensors[i].temp >= sensors[i].threshold) {
            sensors[i].alarm = true;
        } else {
            sensors[i].alarm = false;
        }

        printf("%s - %.2f°C (Threshold: %.2f°C) - %s\n", sensors[i].name, sensors[i].temp, sensors[i].threshold, sensors[i].alarm? "ALARM" : "");
    }
}

int main() {
    addSensor("CPU", 50.0, 70.0);
    addSensor("GPU", 60.0, 80.0);
    addSensor("HDD", 40.0, 50.0);

    printSensors();

    while (true) {
        sleep(10);
        checkTemperatures();
    }

    return 0;
}