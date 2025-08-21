//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_NOT_CONNECTED -1

struct temp_sensor {
    char name[20];
    int value;
    bool connected;
};

void init_temp_sensors(struct temp_sensor* sensors) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        sensors[i].connected = false;
        sensors[i].value = TEMP_SENSOR_NOT_CONNECTED;
    }
}

void connect_temp_sensor(struct temp_sensor* sensors, int index, char* name, int value) {
    sensors[index].connected = true;
    sensors[index].value = value;
    strcpy(sensors[index].name, name);
}

void disconnect_temp_sensor(struct temp_sensor* sensors, int index) {
    sensors[index].connected = false;
    sensors[index].value = TEMP_SENSOR_NOT_CONNECTED;
    sensors[index].name[0] = '\0';
}

void print_temp_sensors(struct temp_sensor* sensors) {
    printf("Temperature sensors:\n");
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        if (sensors[i].connected) {
            printf("  %s: %d\n", sensors[i].name, sensors[i].value);
        }
    }
}

int main() {
    struct temp_sensor temp_sensors[MAX_TEMP_SENSORS];
    init_temp_sensors(temp_sensors);

    while (true) {
        print_temp_sensors(temp_sensors);
        sleep(5);
    }

    return 0;
}