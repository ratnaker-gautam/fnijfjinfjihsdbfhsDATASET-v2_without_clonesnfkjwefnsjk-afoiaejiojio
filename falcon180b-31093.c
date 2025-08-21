//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 8
#define SENSOR_NAME_LEN 16

typedef struct {
    char name[SENSOR_NAME_LEN];
    float temperature;
    time_t last_updated;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_updated = 0;

    num_sensors++;
}

void update_sensor(int index, float temp) {
    sensors[index].temperature = temp;
    sensors[index].last_updated = time(NULL);
}

void print_sensors() {
    printf("Sensor Name     | Temperature (C)\n");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < num_sensors; i++) {
        printf("%-16s | %.2f\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (1) {
        system("vcgencmd measure_temp > temp.txt");

        FILE* file = fopen("temp.txt", "r");
        if (!file) {
            printf("Error reading temperature.\n");
            continue;
        }

        char line[64];
        fgets(line, sizeof(line), file);
        float cpu_temp = atof(line) / 1000;

        rewind(file);
        fgets(line, sizeof(line), file);
        float gpu_temp = atof(line) / 1000;

        update_sensor(0, cpu_temp);
        update_sensor(1, gpu_temp);

        print_sensors();

        fclose(file);
        remove("temp.txt");

        sleep(5);
    }

    return 0;
}