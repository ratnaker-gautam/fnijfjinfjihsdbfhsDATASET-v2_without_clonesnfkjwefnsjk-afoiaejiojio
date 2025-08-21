//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_FILE "/sys/class/thermal/thermal_zone0/temp"

struct temp_sensor {
    char name[20];
    int fd;
    float temp;
};

struct temp_sensor temp_sensors[MAX_TEMP_SENSORS];
int num_sensors = 0;

void add_temp_sensor(char* name) {
    if (num_sensors >= MAX_TEMP_SENSORS) {
        fprintf(stderr, "Maximum number of temperature sensors reached\n");
        exit(1);
    }

    int fd = open(name, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "Error opening temperature sensor %s\n", name);
        exit(1);
    }

    temp_sensors[num_sensors].fd = fd;
    strcpy(temp_sensors[num_sensors].name, name);
    num_sensors++;
}

void remove_temp_sensor(int index) {
    if (index < 0 || index >= num_sensors) {
        fprintf(stderr, "Invalid temperature sensor index\n");
        exit(1);
    }

    close(temp_sensors[index].fd);
    num_sensors--;
}

void update_temps() {
    for (int i = 0; i < num_sensors; i++) {
        char buf[32];
        int len = read(temp_sensors[i].fd, buf, sizeof(buf));
        if (len <= 0) {
            fprintf(stderr, "Error reading temperature sensor %s\n", temp_sensors[i].name);
            continue;
        }

        temp_sensors[i].temp = atof(buf);
    }
}

void print_temps() {
    printf("Temperature sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f\n", temp_sensors[i].name, temp_sensors[i].temp);
    }
}

int main() {
    add_temp_sensor(TEMP_SENSOR_FILE);

    while (1) {
        update_temps();
        print_temps();
        sleep(5);
    }

    return 0;
}