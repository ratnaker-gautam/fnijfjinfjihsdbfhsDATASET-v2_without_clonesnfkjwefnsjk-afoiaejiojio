//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define DEGREES_TO_RADIANS(x) ((x) * M_PI / 180)

typedef struct {
    char name[50];
    float temperature;
    time_t last_updated;
} sensor_t;

void read_sensor_data(sensor_t* sensor, int fd) {
    char buffer[BUFFER_SIZE];
    if (read(fd, buffer, BUFFER_SIZE) > 0) {
        char* token = strtok(buffer, ",");
        strcpy(sensor->name, token);
        token = strtok(NULL, ",");
        sensor->temperature = atof(token);
        sensor->last_updated = time(NULL);
    }
}

int main() {
    int num_sensors = 5;
    sensor_t sensors[num_sensors];
    int i;

    for (i = 0; i < num_sensors; i++) {
        sensors[i].temperature = -1;
    }

    while (1) {
        for (i = 0; i < num_sensors; i++) {
            char filename[50];
            sprintf(filename, "sensor%d.txt", i + 1);
            int fd = open(filename, O_RDONLY);

            if (fd == -1) {
                printf("Error: Could not open file %s\n", filename);
                continue;
            }

            read_sensor_data(&sensors[i], fd);
            close(fd);

            printf("Sensor %d: %.2f degrees Celsius (last updated %s)\n", i + 1, sensors[i].temperature, ctime(&sensors[i].last_updated));
        }

        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}