//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 10
#define MAX_SENSOR_VALUE_LENGTH 10

struct sensor {
    char name[MAX_SENSOR_NAME_LENGTH];
    double value;
};

struct sensor sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name, double value) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strncpy(sensors[num_sensors].name, name, MAX_SENSOR_NAME_LENGTH);
    sensors[num_sensors].value = value;

    num_sensors++;
}

void remove_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    num_sensors--;

    for (int i = index; i < num_sensors; i++) {
        sensors[i] = sensors[i+1];
    }
}

void print_sensors() {
    printf("Sensors:\n");

    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", sensors[i].name, sensors[i].value);
    }
}

void monitor_sensors() {
    while (true) {
        print_sensors();

        for (int i = 0; i < num_sensors; i++) {
            sensors[i].value += 0.1; // Simulate temperature increase

            if (sensors[i].value > 100.0) {
                printf("Warning: %s reached critical temperature!\n", sensors[i].name);
            }
        }

        sleep(1);
    }
}

int main() {
    add_sensor("CPU", 50.0);
    add_sensor("GPU", 60.0);

    monitor_sensors();

    return 0;
}