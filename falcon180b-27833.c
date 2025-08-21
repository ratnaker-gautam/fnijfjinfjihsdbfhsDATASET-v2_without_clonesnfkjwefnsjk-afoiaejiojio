//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_SAMPLES 100

typedef struct {
    char name[20];
    float temperature;
    time_t last_update;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_update = 0;

    num_sensors++;
}

void update_sensor(int index, float temp) {
    sensors[index].temperature = temp;
    sensors[index].last_update = time(NULL);
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("HDD");

    while (1) {
        print_sensors();
        sleep(5);
    }

    return 0;
}