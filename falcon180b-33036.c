//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SENSOR_NUM 10
#define MAX_SENSOR_NAME_LEN 20

// Sensor data structure
typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    double temperature;
    double humidity;
    time_t last_update;
} sensor_data_t;

// Sensor list
sensor_data_t sensors[MAX_SENSOR_NUM];
int sensor_count = 0;

// Function prototypes
void add_sensor(char* name);
void update_sensor_data(int index, double temperature, double humidity);
void print_sensor_data(int index);
void print_all_sensor_data();

// Main function
int main() {
    add_sensor("Room 1");
    add_sensor("Room 2");
    add_sensor("Room 3");

    while (true) {
        system("clear");
        print_all_sensor_data();
        sleep(5);
    }

    return 0;
}

// Add a new sensor to the list
void add_sensor(char* name) {
    if (sensor_count >= MAX_SENSOR_NUM) {
        printf("Error: Maximum sensor count reached.\n");
        return;
    }

    strcpy(sensors[sensor_count].name, name);
    sensors[sensor_count].temperature = 0;
    sensors[sensor_count].humidity = 0;
    sensors[sensor_count].last_update = time(NULL);
    sensor_count++;
}

// Update sensor data
void update_sensor_data(int index, double temperature, double humidity) {
    if (index >= 0 && index < sensor_count) {
        sensors[index].temperature = temperature;
        sensors[index].humidity = humidity;
        sensors[index].last_update = time(NULL);
    } else {
        printf("Error: Invalid sensor index.\n");
    }
}

// Print sensor data for a specific sensor
void print_sensor_data(int index) {
    if (index >= 0 && index < sensor_count) {
        printf("Sensor name: %s\n", sensors[index].name);
        printf("Temperature: %.2f°C\n", sensors[index].temperature);
        printf("Humidity: %.2f%%\n", sensors[index].humidity);
        printf("Last update: %s\n\n", ctime(&sensors[index].last_update));
    } else {
        printf("Error: Invalid sensor index.\n");
    }
}

// Print sensor data for all sensors
void print_all_sensor_data() {
    printf("Sensor List:\n");
    for (int i = 0; i < sensor_count; i++) {
        print_sensor_data(i);
    }
}