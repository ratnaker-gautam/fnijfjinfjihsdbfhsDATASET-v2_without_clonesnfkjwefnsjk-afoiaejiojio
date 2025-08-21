//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_SENSORS 10
#define SENSOR_ERROR -9999

struct sensor {
    char name[20];
    double value;
    time_t last_updated;
};

struct sensor sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char *name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].value = SENSOR_ERROR;
    sensors[num_sensors].last_updated = 0;

    num_sensors++;
}

void update_sensor(int index, double value) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    sensors[index].value = value;
    sensors[index].last_updated = time(NULL);
}

void print_sensors() {
    time_t current_time = time(NULL);

    printf("Sensor Name | Current Value | Last Updated\n");
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].value!= SENSOR_ERROR) {
            printf("%-20s | %.2f | %s\n", sensors[i].name, sensors[i].value, ctime(&sensors[i].last_updated));
        } else {
            printf("%-20s | %s | %s\n", sensors[i].name, "N/A", ctime(&sensors[i].last_updated));
        }
    }
}

int main() {
    add_sensor("CPU Temperature");
    add_sensor("GPU Temperature");
    add_sensor("Ambient Temperature");

    while (true) {
        print_sensors();
        sleep(5);
    }

    return 0;
}