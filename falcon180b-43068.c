//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 20
#define MIN_TEMP -50
#define MAX_TEMP 150

typedef struct {
    char name[SENSOR_NAME_LENGTH];
    int id;
    float temp;
    time_t last_update;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name, int id) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    sensors[num_sensors].name[0] = '\0';
    strncpy(sensors[num_sensors].name, name, SENSOR_NAME_LENGTH-1);
    sensors[num_sensors].id = id;
    sensors[num_sensors].temp = MIN_TEMP;
    sensors[num_sensors].last_update = 0;

    num_sensors++;
}

void remove_sensor(int id) {
    int i;
    for (i = 0; i < num_sensors; i++) {
        if (sensors[i].id == id) {
            sensors[i] = sensors[num_sensors-1];
            num_sensors--;
            break;
        }
    }
}

void update_sensor(int id, float temp) {
    int i;
    for (i = 0; i < num_sensors; i++) {
        if (sensors[i].id == id) {
            sensors[i].temp = temp;
            sensors[i].last_update = time(NULL);
            break;
        }
    }
}

void print_sensors() {
    int i;
    printf("ID\tName\tTemperature\tLast Update\n");
    for (i = 0; i < num_sensors; i++) {
        printf("%d\t%s\t%.2f\t%s\n", sensors[i].id, sensors[i].name, sensors[i].temp, ctime(&sensors[i].last_update));
    }
}

int main() {
    add_sensor("CPU", 1);
    add_sensor("GPU", 2);
    add_sensor("Motherboard", 3);

    while (1) {
        system("clear");
        print_sensors();
        sleep(5);
    }

    return 0;
}