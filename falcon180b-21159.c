//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_SIZE 20
#define SENSOR_VALUE_SIZE 20

typedef struct sensor {
    char name[SENSOR_NAME_SIZE];
    double value;
} sensor_t;

typedef struct {
    sensor_t sensors[MAX_SENSORS];
    int num_sensors;
} temperature_monitor_t;

// Function prototypes
void initialize_monitor(temperature_monitor_t *monitor);
void add_sensor(temperature_monitor_t *monitor, const char *name, double value);
void remove_sensor(temperature_monitor_t *monitor, int index);
void display_sensors(temperature_monitor_t *monitor);

int main() {
    temperature_monitor_t monitor;
    initialize_monitor(&monitor);

    while (1) {
        display_sensors(&monitor);
        sleep(5);
    }

    return 0;
}

void initialize_monitor(temperature_monitor_t *monitor) {
    monitor->num_sensors = 0;
    for (int i = 0; i < MAX_SENSORS; i++) {
        monitor->sensors[i].value = 0.0;
        strcpy(monitor->sensors[i].name, "");
    }
}

void add_sensor(temperature_monitor_t *monitor, const char *name, double value) {
    if (monitor->num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(monitor->sensors[monitor->num_sensors].name, name);
    monitor->sensors[monitor->num_sensors].value = value;

    monitor->num_sensors++;
}

void remove_sensor(temperature_monitor_t *monitor, int index) {
    if (index >= monitor->num_sensors || index < 0) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    monitor->sensors[index].name[0] = '\0';
    monitor->sensors[index].value = 0.0;

    for (int i = index; i < monitor->num_sensors - 1; i++) {
        strcpy(monitor->sensors[i].name, monitor->sensors[i + 1].name);
        monitor->sensors[i].value = monitor->sensors[i + 1].value;
    }

    monitor->num_sensors--;
}

void display_sensors(temperature_monitor_t *monitor) {
    printf("Sensors:\n");
    for (int i = 0; i < monitor->num_sensors; i++) {
        printf("%s: %.2f\n", monitor->sensors[i].name, monitor->sensors[i].value);
    }
}