//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 20

typedef struct {
    char name[SENSOR_NAME_LENGTH];
    double temperature;
    double humidity;
    time_t last_updated;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0.0;
    sensors[num_sensors].humidity = 0.0;
    time(&sensors[num_sensors].last_updated);
    num_sensors++;
}

void update_sensor(int index, double temperature, double humidity) {
    if (index >= num_sensors) {
        printf("Error: Sensor not found.\n");
        return;
    }
    sensors[index].temperature = temperature;
    sensors[index].humidity = humidity;
    time(&sensors[index].last_updated);
}

void print_sensors() {
    printf("Sensor Name | Temperature | Humidity | Last Updated\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%-20s | %.2f C | %.2f %% | %s\n", sensors[i].name, sensors[i].temperature, sensors[i].humidity, ctime(&sensors[i].last_updated));
    }
}

int main() {
    add_sensor("Living Room");
    add_sensor("Kitchen");
    add_sensor("Bedroom");
    add_sensor("Bathroom");

    while (1) {
        print_sensors();
        sleep(10);
    }

    return 0;
}