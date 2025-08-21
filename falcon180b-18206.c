//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <limits.h>

#define TRUE 1
#define FALSE 0

#define MAX_SENSORS 10
#define MIN_TEMP -273.15 // Celsius
#define MAX_TEMP 1000 // Celsius

struct sensor {
    char name[20];
    double last_temperature;
    time_t last_update;
};

void init_sensor(struct sensor *sensor, char *name) {
    strcpy(sensor->name, name);
    sensor->last_temperature = NAN;
    sensor->last_update = 0;
}

int read_temperature(struct sensor *sensor) {
    double temperature;
    FILE *fp;
    char line[100];
    fp = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
    if (fp == NULL) {
        printf("Error reading temperature\n");
        return FALSE;
    }
    fgets(line, sizeof(line), fp);
    fclose(fp);
    temperature = atof(line);
    if (isnan(temperature)) {
        printf("Invalid temperature value\n");
        return FALSE;
    }
    if (temperature < MIN_TEMP || temperature > MAX_TEMP) {
        printf("Temperature out of range\n");
        return FALSE;
    }
    sensor->last_temperature = temperature;
    sensor->last_update = time(NULL);
    return TRUE;
}

int main() {
    struct sensor sensors[MAX_SENSORS];
    int num_sensors = 0;
    char input[100];
    while (num_sensors < MAX_SENSORS) {
        printf("Enter sensor name (or press enter to finish): ");
        fgets(input, sizeof(input), stdin);
        if (input[0] == '\n') {
            break;
        }
        init_sensor(&sensors[num_sensors], input);
        num_sensors++;
    }
    while (TRUE) {
        for (int i = 0; i < num_sensors; i++) {
            if (read_temperature(&sensors[i])) {
                printf("Sensor %s: %.2f°C\n", sensors[i].name, sensors[i].last_temperature);
            }
        }
        sleep(5);
    }
    return 0;
}