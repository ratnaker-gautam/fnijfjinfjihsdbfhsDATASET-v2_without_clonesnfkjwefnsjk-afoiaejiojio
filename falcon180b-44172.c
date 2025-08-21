//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[TEMP_SENSOR_NAME_LENGTH];
    double current_temp;
    double min_temp;
    double max_temp;
    time_t last_updated;
} temp_sensor_t;

temp_sensor_t temp_sensors[MAX_TEMP_SENSORS];
int num_temp_sensors = 0;

void add_temp_sensor(char* name) {
    if (num_temp_sensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of temperature sensors reached.\n");
        return;
    }
    temp_sensor_t* new_sensor = &temp_sensors[num_temp_sensors];
    strncpy(new_sensor->name, name, TEMP_SENSOR_NAME_LENGTH);
    new_sensor->current_temp = 0;
    new_sensor->min_temp = 0;
    new_sensor->max_temp = 0;
    new_sensor->last_updated = 0;
    num_temp_sensors++;
}

void update_temp_sensor(int index, double temp) {
    if (index < 0 || index >= num_temp_sensors) {
        printf("Error: Invalid temperature sensor index.\n");
        return;
    }
    temp_sensor_t* sensor = &temp_sensors[index];
    sensor->current_temp = temp;
    if (temp < sensor->min_temp) {
        sensor->min_temp = temp;
    }
    if (temp > sensor->max_temp) {
        sensor->max_temp = temp;
    }
    sensor->last_updated = time(NULL);
}

void print_temp_sensors() {
    printf("Temperature Sensors:\n");
    printf("---------------------\n");
    for (int i = 0; i < num_temp_sensors; i++) {
        temp_sensor_t* sensor = &temp_sensors[i];
        printf("%-20s %6.2f°C (%6.2f°C - %6.2f°C) Last updated: %s\n",
               sensor->name, sensor->current_temp, sensor->min_temp, sensor->max_temp,
               ctime(&sensor->last_updated));
    }
}

int main() {
    printf("Temperature Monitor Example Program\n");
    printf("---------------------------------\n");
    add_temp_sensor("CPU");
    add_temp_sensor("GPU");
    add_temp_sensor("Mainboard");
    while (1) {
        print_temp_sensors();
        sleep(5);
    }
    return 0;
}