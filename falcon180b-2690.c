//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 20

typedef struct {
    char name[SENSOR_NAME_LENGTH];
    double temperature;
} Sensor;

Sensor sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0.0;
    num_sensors++;
}

void remove_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: invalid sensor index.\n");
        return;
    }
    num_sensors--;
    for (int i = index; i < num_sensors; i++) {
        strcpy(sensors[i].name, sensors[i+1].name);
        sensors[i].temperature = sensors[i+1].temperature;
    }
}

void set_temperature(int index, double temperature) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: invalid sensor index.\n");
        return;
    }
    sensors[index].temperature = temperature;
}

void get_temperature(int index, double* temperature) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: invalid sensor index.\n");
        return;
    }
    *temperature = sensors[index].temperature;
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("MB");

    while (1) {
        print_sensors();
        sleep(1);
    }

    return 0;
}