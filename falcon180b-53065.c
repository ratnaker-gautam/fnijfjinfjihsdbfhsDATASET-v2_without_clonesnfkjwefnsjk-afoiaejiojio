//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10

typedef struct {
    char name[20];
    double temperature;
    time_t last_update;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char *name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_update = 0;

    num_sensors++;
}

void remove_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    num_sensors--;

    for (int i = index; i < num_sensors; i++) {
        strcpy(sensors[i].name, sensors[i+1].name);
        sensors[i].temperature = sensors[i+1].temperature;
        sensors[i].last_update = sensors[i+1].last_update;
    }
}

void update_sensor(int index, double temperature) {
    if (index < 0 || index >= num_sensors) {
        printf("Error: Invalid sensor index.\n");
        return;
    }

    sensors[index].temperature = temperature;
    sensors[index].last_update = time(NULL);
}

void print_sensors() {
    printf("Sensor Name\tTemperature\tLast Update\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s\t%.2f\t%s", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_update));
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (1) {
        system("sensors | grep 'Core 0' | awk '{print $3}'");
        double cpu_temp = atof(system("sensors | grep 'Core 0' | awk '{print $3}'"));
        update_sensor(0, cpu_temp);

        system("nvidia-settings -q gpucoretemp -t");
        double gpu_temp = atof(system("nvidia-settings -q gpucoretemp -t"));
        update_sensor(1, gpu_temp);

        sleep(5);
        print_sensors();
    }

    return 0;
}