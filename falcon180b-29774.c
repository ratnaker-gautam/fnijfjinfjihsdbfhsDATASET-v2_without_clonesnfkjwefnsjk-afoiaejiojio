//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_TEMP_SENSORS 10
#define MIN_TEMP -50
#define MAX_TEMP 150

typedef struct {
    int id;
    char name[20];
    int temperature;
} TemperatureSensor;

void add_sensor(TemperatureSensor* sensors, int num_sensors, int id, char* name) {
    if (num_sensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of temperature sensors reached.\n");
        exit(1);
    }
    sensors[num_sensors].id = id;
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    num_sensors++;
}

void print_sensors(TemperatureSensor* sensors, int num_sensors) {
    printf("ID | Name | Temperature\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%d | %s | %d\n", sensors[i].id, sensors[i].name, sensors[i].temperature);
    }
}

void check_sensors(TemperatureSensor* sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].temperature < MIN_TEMP || sensors[i].temperature > MAX_TEMP) {
            printf("Error: Temperature sensor %d is reporting an invalid temperature of %d degrees.\n", sensors[i].id, sensors[i].temperature);
        }
    }
}

int main() {
    TemperatureSensor sensors[MAX_TEMP_SENSORS];
    int num_sensors = 0;

    add_sensor(sensors, num_sensors, 1, "Sensor 1");
    add_sensor(sensors, num_sensors, 2, "Sensor 2");
    add_sensor(sensors, num_sensors, 3, "Sensor 3");

    print_sensors(sensors, num_sensors);

    check_sensors(sensors, num_sensors);

    return 0;
}