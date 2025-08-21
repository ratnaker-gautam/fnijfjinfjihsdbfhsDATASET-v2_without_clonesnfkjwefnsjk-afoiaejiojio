//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_LENGTH 100

struct sensor {
    char name[MAX_SENSOR_LENGTH];
    float temperature;
    time_t last_updated;
};

void init_sensors(struct sensor *sensors) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].name[0] = '\0';
        sensors[i].temperature = 0;
        sensors[i].last_updated = 0;
    }
}

int get_sensor_index(struct sensor *sensors, char *name) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void update_sensor_temperature(struct sensor *sensors, int index, float temperature) {
    sensors[index].temperature = temperature;
    sensors[index].last_updated = time(NULL);
}

void print_sensors(struct sensor *sensors) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].name[0]!= '\0') {
            printf("%s: %.2f°C (last updated: %s)\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_updated));
        }
    }
}

int main() {
    struct sensor sensors[MAX_SENSORS];
    init_sensors(sensors);

    while (1) {
        printf("Enter sensor name: ");
        char name[MAX_SENSOR_LENGTH];
        scanf("%s", name);

        int index = get_sensor_index(sensors, name);
        if (index == -1) {
            printf("Sensor not found.\n");
            continue;
        }

        printf("Enter temperature: ");
        float temperature;
        scanf("%f", &temperature);

        update_sensor_temperature(sensors, index, temperature);
        printf("Temperature updated.\n");
    }

    return 0;
}