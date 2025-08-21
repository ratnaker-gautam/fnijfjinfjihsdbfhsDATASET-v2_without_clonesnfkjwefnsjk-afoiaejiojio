//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    char value[MAX_SENSOR_VALUE_LENGTH];
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char *name, char *value) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    strcpy(sensors[num_sensors].value, value);
    num_sensors++;
}

void print_sensors() {
    printf("Current sensor readings:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %s\n", sensors[i].name, sensors[i].value);
    }
}

int main() {
    srand(time(0));

    add_sensor("CPU", "50°C");
    add_sensor("GPU", "60°C");
    add_sensor("Motherboard", "40°C");

    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            float value = atof(sensors[i].value);
            value += rand() % 10 - 5;
            if (value < 0) {
                value = 0;
            }
            if (value > 100) {
                value = 100;
            }
            sprintf(sensors[i].value, "%.2f°C", value);
        }
        print_sensors();
        sleep(1);
    }

    return 0;
}