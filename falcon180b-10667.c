//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10
#define MAX_SENSOR_VALUE_DIGITS 5

typedef struct sensor {
    char name[MAX_SENSOR_NAME_LENGTH];
    double value;
    char value_str[MAX_SENSOR_VALUE_LENGTH];
} Sensor;

int num_sensors;
Sensor sensors[MAX_SENSORS];

void init_sensor_name(Sensor *sensor, const char *name) {
    strncpy(sensor->name, name, MAX_SENSOR_NAME_LENGTH);
}

void init_sensor_value(Sensor *sensor, double value) {
    sensor->value = value;
    sprintf(sensor->value_str, "%.*f", MAX_SENSOR_VALUE_DIGITS, value);
}

int add_sensor(const char *name, double value) {
    if (num_sensors >= MAX_SENSORS) {
        return -1;
    }

    Sensor *sensor = &sensors[num_sensors];
    init_sensor_name(sensor, name);
    init_sensor_value(sensor, value);

    num_sensors++;

    return 0;
}

int main() {
    add_sensor("CPU", 50.0);
    add_sensor("GPU", 60.0);
    add_sensor("HDD", 30.0);

    while (1) {
        system("clear");

        printf("Temperature Monitor\n\n");
        for (int i = 0; i < num_sensors; i++) {
            printf("%s: %s\n", sensors[i].name, sensors[i].value_str);
        }

        sleep(5);
    }

    return 0;
}