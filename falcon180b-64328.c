//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate angle between two points
double angle(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return atan2(dy, dx);
}

// Function to calculate new position of vehicle based on current position, speed and direction
void update_position(double* x, double* y, double speed, double direction) {
    double new_x = *x + speed * cos(direction);
    double new_y = *y + speed * sin(direction);
    *x = new_x;
    *y = new_y;
}

// Function to simulate vehicle movement
void simulate_vehicle(double x, double y, double speed, double direction, int duration) {
    double start_time = clock();
    while (clock() - start_time < duration * CLOCKS_PER_SEC) {
        update_position(&x, &y, speed, direction);
    }
}

int main() {
    srand(time(NULL));

    double x = rand() % 1000;
    double y = rand() % 1000;
    double speed = rand() % 100;
    double direction = rand() % 360;

    printf("Initial position: (%.2f, %.2f)\n", x, y);
    printf("Speed: %.2f\n", speed);
    printf("Direction: %.2f degrees\n", direction);

    simulate_vehicle(x, y, speed, direction, 10);

    printf("Final position: (%.2f, %.2f)\n", x, y);

    return 0;
}