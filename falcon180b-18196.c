//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SENSORS 10
#define MAX_SAMPLES 100

typedef struct {
    char name[20];
    float temperature;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char *name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Too many sensors!\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;

    num_sensors++;
}

void remove_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index!\n");
        return;
    }

    num_sensors--;

    for (int i = index; i < num_sensors; i++) {
        strcpy(sensors[i].name, sensors[i+1].name);
        sensors[i].temperature = sensors[i+1].temperature;
    }
}

void update_temperature(int index, float temp) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index!\n");
        return;
    }

    sensors[index].temperature = temp;
}

void print_sensors() {
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (true) {
        system("clear");
        printf("Temperature Monitor\n\n");
        print_sensors();

        sleep(5);
    }

    return 0;
}