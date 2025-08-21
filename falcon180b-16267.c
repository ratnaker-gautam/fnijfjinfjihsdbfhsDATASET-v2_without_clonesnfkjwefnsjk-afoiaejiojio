//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10

struct sensor {
    char name[10];
    int value;
};

struct sensor sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].value = 0;
    num_sensors++;
}

void set_sensor_value(int index, int value) {
    if (index >= 0 && index < num_sensors) {
        sensors[index].value = value;
    } else {
        printf("Error: Invalid sensor index.\n");
    }
}

int get_sensor_value(char* name) {
    int index = -1;

    for (int i = 0; i < num_sensors; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index >= 0) {
        return sensors[index].value;
    } else {
        printf("Error: Sensor not found.\n");
        return -1;
    }
}

void print_sensor_values() {
    printf("Sensor values:\n");

    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %d\n", sensors[i].name, sensors[i].value);
    }
}

int main() {
    add_sensor("Temperature");
    add_sensor("Humidity");
    add_sensor("Light");

    set_sensor_value(0, 25);
    set_sensor_value(1, 50);
    set_sensor_value(2, 75);

    print_sensor_values();

    return 0;
}