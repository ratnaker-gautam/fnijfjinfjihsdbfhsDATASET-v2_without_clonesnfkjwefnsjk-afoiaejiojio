//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000

// Function to generate a random number between 0 and 1
double rand_double() {
    return (double)rand() / RAND_MAX;
}

// Function to generate a random number between 0 and 100
int rand_int(int max) {
    return (int)rand_double() * max;
}

// Function to generate a random direction
int rand_direction() {
    if (rand_double() < 0.5) {
        return 0; // Up
    } else {
        return 1; // Down
    }
}

// Function to generate a random velocity
double rand_velocity() {
    return (double)rand_double() * 10 - 5;
}

// Function to generate a random acceleration
double rand_acceleration() {
    return (double)rand_double() * 0.5 - 0.25;
}

// Function to generate a random time of day
int rand_time_of_day() {
    return (int)rand_double() * 24;
}

// Function to simulate traffic flow
void simulate_traffic_flow() {
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        double x = (double)rand_int(100) / 100.0;
        double y = (double)rand_int(100) / 100.0;
        double velocity = rand_velocity();
        double acceleration = rand_acceleration();
        int direction = rand_direction();
        int time_of_day = rand_time_of_day();

        printf("(%.2f, %.2f) -> (%.2f, %.2f) @ %.2f km/h\n", x, y, x + velocity * direction * time_of_day * 60, y + velocity * direction * time_of_day * 60, velocity);
    }
}

int main() {
    simulate_traffic_flow();
    return 0;
}