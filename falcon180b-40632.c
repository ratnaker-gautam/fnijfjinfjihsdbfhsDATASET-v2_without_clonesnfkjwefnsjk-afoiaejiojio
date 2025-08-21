//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    char value[MAX_SENSOR_VALUE_LENGTH];
} sensor_t;

void add_sensor(sensor_t *sensors, int num_sensors, char *name, char *value) {
    int i;
    for (i = 0; i < num_sensors; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            strcpy(sensors[i].value, value);
            return;
        }
    }
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    strcpy(sensors[num_sensors].value, value);
    num_sensors++;
}

void print_sensors(sensor_t *sensors, int num_sensors) {
    int i;
    for (i = 0; i < num_sensors; i++) {
        printf("%s: %s\n", sensors[i].name, sensors[i].value);
    }
}

int main() {
    int num_sensors = 0;
    sensor_t sensors[MAX_SENSORS];

    add_sensor(sensors, num_sensors, "CPU Temperature", "60C");
    add_sensor(sensors, num_sensors, "GPU Temperature", "70C");
    add_sensor(sensors, num_sensors, "Fan Speed", "2500RPM");

    while (1) {
        print_sensors(sensors, num_sensors);
        sleep(5);
    }

    return 0;
}