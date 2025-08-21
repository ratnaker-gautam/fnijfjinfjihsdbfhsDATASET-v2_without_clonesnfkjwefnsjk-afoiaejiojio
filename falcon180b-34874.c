//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    char value[MAX_SENSOR_VALUE_LENGTH];
    float temperature;
    time_t last_update_time;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name, char* value) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    strcpy(sensors[num_sensors].value, value);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_update_time = 0;

    num_sensors++;
}

void update_sensor(int index, char* value) {
    sensors[index].last_update_time = time(NULL);
    if (strcmp(sensors[index].value, value)!= 0) {
        strcpy(sensors[index].value, value);
        sensors[index].temperature = 0;
    }
}

float get_temperature(int index) {
    if (sensors[index].last_update_time == 0) {
        return 0;
    }

    time_t current_time = time(NULL);
    int seconds_since_update = difftime(current_time, sensors[index].last_update_time);

    if (seconds_since_update > 10) {
        return 0;
    }

    char* endptr;
    sensors[index].temperature = strtof(sensors[index].value, &endptr);

    return sensors[index].temperature;
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", sensors[i].name, get_temperature(i));
    }
}

int main() {
    add_sensor("CPU", "/sys/class/thermal/thermal_zone0/temp");
    add_sensor("GPU", "/sys/class/drm/card0/device/hwmon/hwmon0/temp1_input");

    while (1) {
        print_sensors();
        sleep(5);
    }

    return 0;
}