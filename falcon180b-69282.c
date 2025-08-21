//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 50

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    float temperature;
} sensor_t;

int num_sensors = 0;
sensor_t sensors[MAX_SENSORS];

void add_sensor(char* name, float temperature) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = temperature;
    num_sensors++;
}

void remove_sensor(int index) {
    if (index >= num_sensors || index < 0) {
        printf("Error: Invalid sensor index.\n");
        return;
    }
    num_sensors--;
    for (int i = index; i < num_sensors; i++) {
        memcpy(&sensors[i], &sensors[i+1], sizeof(sensor_t));
    }
}

void update_sensor(int index, float temperature) {
    if (index >= num_sensors || index < 0) {
        printf("Error: Invalid sensor index.\n");
        return;
    }
    sensors[index].temperature = temperature;
}

void print_sensors() {
    printf("Temperature sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f degrees Celsius\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU", 50.0);
    add_sensor("GPU", 60.0);
    add_sensor("HDD", 40.0);
    print_sensors();
    remove_sensor(1);
    update_sensor(0, 45.0);
    print_sensors();
    return 0;
}