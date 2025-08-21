//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define STEER_ANGLE_MAX 45
#define STEER_ANGLE_MIN -45

typedef struct {
    int id;
    float x, y, theta;
    int speed;
    int steer_angle;
} Vehicle;

void write_vehicle_state_to_file(const char *filename, const Vehicle *vehicle) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fprintf(file, "%d,%.2f,%.2f,%.2f,%d,%d\n", vehicle->id, vehicle->x, vehicle->y, vehicle->theta, vehicle->speed, vehicle->steer_angle);
    fclose(file);
}

void read_vehicle_state_from_file(const char *filename, Vehicle *vehicle) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    fscanf(file, "%d,%.2f,%.2f,%.2f,%d,%d\n", &vehicle->id, &vehicle->x, &vehicle->y, &vehicle->theta, &vehicle->speed, &vehicle->steer_angle);
    fclose(file);
}

void randomize_vehicle_state(Vehicle *vehicle) {
    vehicle->x = rand() % 100 + 1;
    vehicle->y = rand() % 100 + 1;
    vehicle->theta = rand() % 360 / 10.0;
    vehicle->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    vehicle->steer_angle = rand() % (STEER_ANGLE_MAX - STEER_ANGLE_MIN + 1) + STEER_ANGLE_MIN;
}

void update_vehicle_state(Vehicle *vehicle) {
    vehicle->speed += vehicle->steer_angle / 10.0;

    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    } else if (vehicle->speed < MIN_SPEED) {
        vehicle->speed = MIN_SPEED;
    }

    vehicle->x += cosf(vehicle->theta) * vehicle->speed * 0.1;
    vehicle->y += sinf(vehicle->theta) * vehicle->speed * 0.1;
}

int main() {
    srand(time(NULL));

    const char *filename = "vehicle_state.txt";
    Vehicle vehicle;

    while (1) {
        randomize_vehicle_state(&vehicle);
        write_vehicle_state_to_file(filename, &vehicle);
        sleep(1);
        update_vehicle_state(&vehicle);
        write_vehicle_state_to_file(filename, &vehicle);
    }

    return 0;
}