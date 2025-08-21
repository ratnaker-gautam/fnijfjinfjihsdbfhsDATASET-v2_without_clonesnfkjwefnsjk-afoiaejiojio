//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_STEPS 10000
#define STEP_SIZE 0.025
#define NUM_SENSEORS 3
#define FILE_NAME "fitness.dat"

typedef struct {
    int id;
    float x, y, z;
} SensorData;

void read_sensor_data(int *sensor_data_id, SensorData *sensor_data);
void save_data_to_file(int id, SensorData data);
void calculate_distance(SensorData current, SensorData previous, float *distance);
void main() {
    int sensor_data_id[NUM_SENSEORS];
    SensorData current_data[NUM_SENSEORS], previous_data[NUM_SENSEORS];
    float total_distance = 0.0;

    for (int i = 0; i < MAX_STEPS; ++i) {
        read_sensor_data(sensor_data_id, current_data);

        if (i > 0) {
            read_sensor_data(sensor_data_id, previous_data);
            float step_distance;
            calculate_distance(current_data[0], previous_data[0], &step_distance);
            total_distance += step_distance;
        }

        save_data_to_file(sensor_data_id[0], current_data[0]);

        usleep(100000); // sleep for 100ms
    }

    printf("Total distance covered: %.2f meters\n", total_distance);
}

void read_sensor_data(int *sensor_data_id, SensorData *sensor_data) {
    int fd = open("/dev/random", O_RDONLY);

    if (fd < 0) {
        perror("Failed to open device file");
        exit(EXIT_FAILURE);
    }

    read(fd, sensor_data, sizeof(SensorData));
    close(fd);

    sensor_data->id = rand() % 100;
}

void save_data_to_file(int id, SensorData data) {
    int fd = open(FILE_NAME, O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Failed to open or create file");
        exit(EXIT_FAILURE);
    }

    write(fd, &id, sizeof(int));
    write(fd, &data, sizeof(SensorData));

    close(fd);
}

void calculate_distance(SensorData current, SensorData previous, float *distance) {
    float dx = current.x - previous.x;
    float dy = current.y - previous.y;
    float dz = current.z - previous.z;

    *distance = sqrt(dx * dx + dy * dy + dz * dz) * STEP_SIZE;
}