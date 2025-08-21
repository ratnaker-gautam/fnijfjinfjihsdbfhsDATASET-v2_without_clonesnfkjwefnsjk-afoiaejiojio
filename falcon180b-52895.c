//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_SENSORS 10
#define MAX_TEMP_DATA 100
#define MIN_TEMP -100
#define MAX_TEMP 100
#define MIN_ALARM_TEMP 25
#define MAX_ALARM_TEMP 35

typedef struct {
    char name[50];
    float temp;
    bool alarm;
} TempSensor;

void init_temp_sensors(TempSensor* sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].name[0] = '\0';
        sensors[i].temp = 0;
        sensors[i].alarm = FALSE;
    }
}

void add_temp_data(TempSensor* sensors, int num_sensors, float temp) {
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].temp = temp;
    }
}

void print_temp_data(TempSensor* sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        printf("Sensor %d: %s %.2f\n", i+1, sensors[i].name, sensors[i].temp);
    }
}

int main() {
    // Initialize temperature sensors
    TempSensor temp_sensors[MAX_TEMP_SENSORS];
    init_temp_sensors(temp_sensors, MAX_TEMP_SENSORS);

    // Add temperature data
    add_temp_data(temp_sensors, MAX_TEMP_SENSORS, 25.5);

    // Print temperature data
    print_temp_data(temp_sensors, MAX_TEMP_SENSORS);

    // Set alarm for sensor 1
    temp_sensors[0].alarm = TRUE;

    // Print temperature data with alarm
    print_temp_data(temp_sensors, MAX_TEMP_SENSORS);

    return 0;
}