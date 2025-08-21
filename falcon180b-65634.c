//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_ERROR -9999

typedef struct {
    char name[20];
    int temp;
    int last_updated;
} TempSensor;

void init_temp_sensors(TempSensor *sensors) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        sensors[i].temp = TEMP_SENSOR_ERROR;
        sensors[i].last_updated = 0;
    }
}

int get_temp_sensor_index(TempSensor *sensors, char *name) {
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void update_temp_sensor(TempSensor *sensors, int index, int temp) {
    sensors[index].temp = temp;
    sensors[index].last_updated = time(NULL);
}

int get_temp_sensor_value(TempSensor *sensors, char *name) {
    int index = get_temp_sensor_index(sensors, name);
    if (index == -1) {
        return TEMP_SENSOR_ERROR;
    }
    if (sensors[index].temp == TEMP_SENSOR_ERROR) {
        return TEMP_SENSOR_ERROR;
    }
    if (sensors[index].last_updated + 5 < time(NULL)) {
        return TEMP_SENSOR_ERROR;
    }
    return sensors[index].temp;
}

void print_temp_sensors(TempSensor *sensors) {
    printf("Name\t\tTemperature\n");
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        if (sensors[i].temp!= TEMP_SENSOR_ERROR) {
            printf("%s\t\t%d\n", sensors[i].name, sensors[i].temp);
        }
    }
}

int main() {
    TempSensor sensors[MAX_TEMP_SENSORS];
    init_temp_sensors(sensors);

    while (1) {
        system("clear");
        printf("Enter a temperature sensor name:\n");
        scanf("%s", sensors[0].name);
        int temp = get_temp_sensor_value(sensors, sensors[0].name);
        if (temp == TEMP_SENSOR_ERROR) {
            printf("Temperature sensor not found or error.\n");
        } else {
            printf("The temperature is %d degrees.\n", temp);
        }
        print_temp_sensors(sensors);
        sleep(1);
    }

    return 0;
}