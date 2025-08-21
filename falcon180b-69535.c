//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double value;
    time_t last_updated;
} Sensor;

int num_sensors = 0;
Sensor sensors[MAX_SENSORS];

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached\n");
        return;
    }

    Sensor* new_sensor = &sensors[num_sensors];
    strcpy(new_sensor->name, name);
    new_sensor->value = 0;
    new_sensor->last_updated = 0;

    num_sensors++;
}

void remove_sensor(int index) {
    if (index >= num_sensors || index < 0) {
        printf("Error: Invalid sensor index\n");
        return;
    }

    num_sensors--;
    for (int i = index; i < num_sensors; i++) {
        sensors[i] = sensors[i+1];
    }
}

int get_sensor_index(char* name) {
    for (int i = 0; i < num_sensors; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void update_sensor_value(int index, double value) {
    if (index >= num_sensors || index < 0) {
        printf("Error: Invalid sensor index\n");
        return;
    }

    sensors[index].value = value;
    sensors[index].last_updated = time(NULL);
}

void display_sensors() {
    printf("Name\tValue\tLast Updated\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s\t%.2f\t%s", sensors[i].name, sensors[i].value, ctime(&sensors[i].last_updated));
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("RAM");

    while (1) {
        display_sensors();
        sleep(1);
    }

    return 0;
}