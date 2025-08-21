//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 20
#define SENSOR_VALUE_LENGTH 10

struct sensor {
    char name[SENSOR_NAME_LENGTH];
    double value;
    time_t last_updated;
};

int num_sensors = 0;
struct sensor sensors[MAX_SENSORS];

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].value = 0.0;
    sensors[num_sensors].last_updated = time(NULL);
    num_sensors++;
}

void update_sensor_value(int index, double value) {
    sensors[index].value = value;
    sensors[index].last_updated = time(NULL);
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f (last updated %s)\n", sensors[i].name, sensors[i].value, ctime(&sensors[i].last_updated));
    }
}

int main() {
    add_sensor("CPU Temperature");
    add_sensor("GPU Temperature");
    add_sensor("Motherboard Temperature");
    add_sensor("Hard Drive Temperature");
    add_sensor("Fan Speed");

    while (1) {
        print_sensors();
        sleep(5);
    }

    return 0;
}