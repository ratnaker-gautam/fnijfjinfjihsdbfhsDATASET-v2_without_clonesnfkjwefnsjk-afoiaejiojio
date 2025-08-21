//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LEN 20
#define MAX_SENSOR_VALUE_LEN 20
#define MAX_SENSOR_VALUE_COUNT 100

typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    char value[MAX_SENSOR_VALUE_LEN];
    float temp;
    int value_count;
    time_t last_update_time;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int sensor_count;

void add_sensor(char* name, char* value, float temp) {
    if (sensor_count < MAX_SENSORS) {
        strcpy(sensors[sensor_count].name, name);
        strcpy(sensors[sensor_count].value, value);
        sensors[sensor_count].temp = temp;
        sensors[sensor_count].value_count = 0;
        sensors[sensor_count].last_update_time = time(NULL);
        sensor_count++;
    } else {
        printf("Error: Maximum number of sensors reached.\n");
    }
}

void update_sensor(char* name, char* value) {
    int i;
    for (i = 0; i < sensor_count; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            strcpy(sensors[i].value, value);
            sensors[i].last_update_time = time(NULL);
            sensors[i].value_count++;
            break;
        }
    }
}

void print_sensors() {
    int i;
    printf("Sensor Name\tValue\tTemperature\tLast Update\tUpdates\n");
    for (i = 0; i < sensor_count; i++) {
        printf("%-20s%-20s%6.2f%10ld%10d\n", sensors[i].name, sensors[i].value, sensors[i].temp, sensors[i].last_update_time, sensors[i].value_count);
    }
}

int main() {
    add_sensor("CPU", "Core 0", 30);
    add_sensor("CPU", "Core 1", 35);
    add_sensor("GPU", "NVIDIA GeForce GTX 1050 Ti", 40);
    add_sensor("RAM", "DDR4 8GB", 25);
    add_sensor("HDD", "Seagate Barracuda 1TB", 30);
    add_sensor("Fan", "CPU Fan", 20);
    add_sensor("Fan", "Case Fan", 15);

    while (true) {
        print_sensors();
        sleep(5);
    }

    return 0;
}