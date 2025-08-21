//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    struct timeval start, end;
    int i, j, num_vehicles = 100;
    float speed = 30.0;
    float duration = 60.0;
    float x_position[num_vehicles], y_position[num_vehicles];
    float distance_traveled[num_vehicles];
    float time_traveled[num_vehicles];
    float avg_speed = 0.0;

    printf("Starting traffic flow simulation\n");

    // Initialize vehicle positions and velocities
    for (i = 0; i < num_vehicles; i++) {
        x_position[i] = rand() % 100 - 50;
        y_position[i] = rand() % 100 - 50;
        distance_traveled[i] = 0.0;
        time_traveled[i] = 0.0;
    }

    // Begin simulation
    gettimeofday(&start, NULL);
    while (time_traveled[0] < duration) {
        // Move vehicles
        for (i = 0; i < num_vehicles; i++) {
            if (distance_traveled[i] < speed) {
                distance_traveled[i] += speed;
            } else {
                distance_traveled[i] = speed;
            }
            time_traveled[i] += speed / 60.0;
            x_position[i] += distance_traveled[i] * cos(y_position[i] * 3.14159265358979323846 / 180.0);
            y_position[i] += distance_traveled[i] * sin(y_position[i] * 3.14159265358979323846 / 180.0);
        }

        // Check for collisions
        for (i = 0; i < num_vehicles; i++) {
            for (j = i + 1; j < num_vehicles; j++) {
                if (x_position[i] == x_position[j] && y_position[i] == y_position[j]) {
                    printf("Collision detected at (%f, %f)\n", x_position[i], y_position[i]);
                    exit(1);
                }
            }
        }

        // Update simulation state
        for (i = 0; i < num_vehicles; i++) {
            printf("Vehicle %d at (%f, %f), distance traveled: %f, time traveled: %f\n", i + 1, x_position[i], y_position[i], distance_traveled[i], time_traveled[i]);
        }
        fflush(stdout);
    }

    gettimeofday(&end, NULL);
    printf("Simulation complete in %f seconds\n", (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0);
    return 0;
}