//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10

typedef struct {
    char name[20];
    float temperature;
} sensor_t;

void init_sensors(sensor_t sensors[MAX_SENSORS]) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].name[0] = '\0';
        sensors[i].temperature = 0.0;
    }
}

void add_sensor(sensor_t sensors[MAX_SENSORS], char* name) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].name[0] == '\0') {
            strcpy(sensors[i].name, name);
            break;
        }
    }
}

void update_sensor(sensor_t sensors[MAX_SENSORS], char* name, float temperature) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            sensors[i].temperature = temperature;
            printf("Sensor %s updated to %.2f°C\n", name, temperature);
            break;
        }
    }
}

void display_sensors(sensor_t sensors[MAX_SENSORS]) {
    printf("Sensors:\n");
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].name[0]!= '\0') {
            printf("%s: %.2f°C\n", sensors[i].name, sensors[i].temperature);
        }
    }
}

int main() {
    sensor_t sensors[MAX_SENSORS];
    init_sensors(sensors);

    add_sensor(sensors, "CPU");
    add_sensor(sensors, "GPU");
    add_sensor(sensors, "HDD");

    update_sensor(sensors, "CPU", 50.0);
    update_sensor(sensors, "GPU", 60.0);
    update_sensor(sensors, "HDD", 40.0);

    display_sensors(sensors);

    return 0;
}