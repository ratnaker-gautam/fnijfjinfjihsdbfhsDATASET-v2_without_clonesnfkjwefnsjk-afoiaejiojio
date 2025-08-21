//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LEN 20
#define HISTORY_SIZE 100

typedef struct {
    char name[SENSOR_NAME_LEN];
    float temperature;
    float history[HISTORY_SIZE];
    int history_index;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors;

void init_sensor(sensor_t *sensor, char *name) {
    strcpy(sensor->name, name);
    sensor->temperature = 0.0;
    memset(sensor->history, 0.0, sizeof(sensor->history));
    sensor->history_index = 0;
}

void update_sensor(sensor_t *sensor, float new_temperature) {
    sensor->temperature = new_temperature;
    sensor->history[sensor->history_index] = new_temperature;
    sensor->history_index = (sensor->history_index + 1) % HISTORY_SIZE;
}

void print_sensor_history(sensor_t *sensor) {
    printf("History for %s:\n", sensor->name);
    for (int i = 0; i < HISTORY_SIZE; i++) {
        printf("%f\n", sensor->history[i]);
    }
}

int main() {
    srand(time(NULL));
    num_sensors = rand() % MAX_SENSORS + 1;
    for (int i = 0; i < num_sensors; i++) {
        char name[SENSOR_NAME_LEN];
        sprintf(name, "Sensor %d", i + 1);
        init_sensor(&sensors[i], name);
    }

    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            float new_temperature = rand() % 100 + 1;
            update_sensor(&sensors[i], new_temperature);
            printf("New temperature for %s: %.2f\n", sensors[i].name, new_temperature);
        }
        sleep(1);
    }

    return 0;
}