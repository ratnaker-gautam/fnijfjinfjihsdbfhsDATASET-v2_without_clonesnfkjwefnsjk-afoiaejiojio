//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Global variables for robot position and orientation
double x, y, theta;

// Function prototypes
void move(double distance, double angle);
void turn(double angle);

int main() {
    srand(time(NULL));

    // Initialize robot position and orientation
    x = rand() % 100;
    y = rand() % 100;
    theta = rand() % 360;

    // Example movement sequence
    move(50, 90);
    turn(180);
    move(25, -135);
    turn(90);
    move(75, 45);

    return 0;
}

// Move the robot forward by the given distance and turn by the given angle
void move(double distance, double angle) {
    double dx = distance * cos(theta * PI / 180);
    double dy = distance * sin(theta * PI / 180);
    double dtheta = angle * PI / 180;

    x += dx;
    y += dy;
    theta += dtheta;

    printf("Moved %.2f units at an angle of %.2f degrees.\n", distance, angle);
}

// Turn the robot by the given angle
void turn(double angle) {
    double dtheta = angle * PI / 180;

    theta += dtheta;

    printf("Turned %.2f degrees.\n", angle);
}