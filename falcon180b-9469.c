//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEMP_SENSORS 10
#define MAX_SENSOR_NAME_LEN 20

typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    float temperature;
} temperature_sensor_t;

int num_sensors = 0;
temperature_sensor_t sensors[MAX_TEMP_SENSORS];

void add_sensor(char* name, float temperature) {
    if (num_sensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = temperature;
    num_sensors++;
}

void update_sensor(int index, char* name, float temperature) {
    if (index >= num_sensors) {
        printf("Error: Sensor index out of range.\n");
        return;
    }

    strcpy(sensors[index].name, name);
    sensors[index].temperature = temperature;
}

void remove_sensor(int index) {
    if (index >= num_sensors) {
        printf("Error: Sensor index out of range.\n");
        return;
    }

    num_sensors--;
    for (int i = index; i < num_sensors; i++) {
        sensors[i] = sensors[i+1];
    }
}

void display_sensors() {
    printf("Temperature Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f°C\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU", 50.0);
    add_sensor("GPU", 60.0);
    add_sensor("Motherboard", 40.0);

    display_sensors();

    update_sensor(0, "CPU", 55.0);
    remove_sensor(2);

    display_sensors();

    return 0;
}