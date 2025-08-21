//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LEN 64
#define SENSOR_VALUE_LEN 64

typedef struct {
    char name[SENSOR_NAME_LEN];
    char value[SENSOR_VALUE_LEN];
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char *name, char *value) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    strcpy(sensors[num_sensors].value, value);
    num_sensors++;
}

void remove_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    for (int i = index; i < num_sensors - 1; i++) {
        strcpy(sensors[i].name, sensors[i+1].name);
        strcpy(sensors[i].value, sensors[i+1].value);
    }

    num_sensors--;
}

void update_sensors() {
    // TODO: Implement sensor update logic here
}

void print_sensors() {
    printf("Temperature Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %s\n", sensors[i].name, sensors[i].value);
    }
}

int main() {
    add_sensor("CPU", "25.5");
    add_sensor("GPU", "45.3");
    print_sensors();

    while (1) {
        update_sensors();
        sleep(5);
        print_sensors();
    }

    return 0;
}