//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LEN 32
#define MAX_SENSOR_VALUE_LEN 16

typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    char value[MAX_SENSOR_VALUE_LEN];
    int enabled;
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
    sensors[num_sensors].enabled = TRUE;

    num_sensors++;
}

void remove_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    sensors[index].enabled = FALSE;
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].enabled) {
            printf("%s: %s\n", sensors[i].name, sensors[i].value);
        }
    }
}

int main() {
    add_sensor("CPU", "60°C");
    add_sensor("GPU", "70°C");
    add_sensor("HDD", "40°C");

    print_sensors();

    remove_sensor(1);

    print_sensors();

    return 0;
}