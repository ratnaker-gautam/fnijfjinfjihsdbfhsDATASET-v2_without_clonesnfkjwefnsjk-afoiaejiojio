//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double last_value;
    time_t last_update;
} sensor_t;

sensor_t sensors[MAX_SENSORS];

void add_sensor(const char* name) {
    for(int i = 0; i < MAX_SENSORS; i++) {
        if(sensors[i].name[0] == '\0') {
            strcpy(sensors[i].name, name);
            sensors[i].last_value = 0;
            sensors[i].last_update = 0;
            return;
        }
    }
    printf("Error: Maximum number of sensors reached.\n");
}

void update_sensor_value(int index, double value) {
    sensors[index].last_value = value;
    sensors[index].last_update = time(NULL);
}

double get_sensor_value(int index) {
    if(sensors[index].last_update == 0) {
        return 0;
    }
    time_t current_time = time(NULL);
    int seconds_since_update = difftime(current_time, sensors[index].last_update);
    if(seconds_since_update > 5) {
        return sensors[index].last_value;
    } else {
        return sensors[index].last_value * (5 - seconds_since_update) / 5;
    }
}

void print_sensor_values() {
    printf("Sensor\tValue\n");
    for(int i = 0; i < MAX_SENSORS; i++) {
        if(sensors[i].name[0]!= '\0') {
            printf("%-20s", sensors[i].name);
            printf("%s", "%.2f");
        }
    }
    printf("\n");
    for(int i = 0; i < MAX_SENSORS; i++) {
        if(sensors[i].name[0]!= '\0') {
            printf("%-20s", "");
            printf("%s", get_sensor_value(i) == 0? "-" : "OK");
        }
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("Motherboard");
    add_sensor("Hard Drive");
    add_sensor("Fan");

    while(1) {
        print_sensor_values();
        sleep(5);
    }

    return 0;
}