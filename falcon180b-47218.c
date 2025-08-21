//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate distance between two points
double distance(double x1, double y1, double z1, double x2, double y2, double z2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    double dz = z2 - z1;

    return sqrt(dx*dx + dy*dy + dz*dz);
}

// Function to calculate time dilation factor
double time_dilation(double v, double c) {
    return sqrt(1 - pow(v, 2)/(c*c));
}

// Function to calculate new position and time after time travel
void time_travel(double x, double y, double z, double t, double v, double dt) {
    double dx, dy, dz, new_t, new_v;

    // Calculate new velocity
    new_v = v*time_dilation(v, 299792.458);

    // Calculate new position
    dx = x + v*dt;
    dy = y + v*dt;
    dz = z + v*dt;

    // Calculate new time
    new_t = t + dt/time_dilation(v, 299792.458);

    // Print results
    printf("New position: (%lf, %lf, %lf)\n", dx, dy, dz);
    printf("New time: %lf\n", new_t);
}

int main() {
    double x, y, z, t, v, dt;

    // Get initial position and velocity from user
    printf("Enter initial position (x, y, z): ");
    scanf("%lf %lf %lf", &x, &y, &z);

    printf("Enter initial velocity: ");
    scanf("%lf", &v);

    // Get destination time from user
    printf("Enter destination time: ");
    scanf("%lf", &t);

    // Get time travel duration from user
    printf("Enter time travel duration: ");
    scanf("%lf", &dt);

    // Calculate distance between initial and final positions
    double distance_traveled = distance(x, y, z, x+v*t, y+v*t, z+v*t);

    // Calculate time dilation factor
    double time_dilation_factor = time_dilation(v, 299792.458);

    // Calculate actual time travel duration
    dt = dt/time_dilation_factor;

    // Perform time travel
    time_travel(x, y, z, t, v, dt);

    // Print results
    printf("Distance traveled: %lf\n", distance_traveled);

    return 0;
}