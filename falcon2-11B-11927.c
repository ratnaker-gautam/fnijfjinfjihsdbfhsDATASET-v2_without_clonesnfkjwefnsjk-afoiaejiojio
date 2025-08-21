//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <math.h>

#define PI 3.1415926535897932384626433832795

int main() {
    // Initialize variables
    double x = 0.0;
    double y = 0.0;
    double x_change = 0.0;
    double y_change = 0.0;
    double velocity = 0.0;
    double radius = 1.0;
    double bounce_multiplier = 0.8;
    double bounce_multiplier_squared = bounce_multiplier * bounce_multiplier;
    int bounce_count = 0;

    // Loop until the ball hits the ground
    while (y > 0) {
        // Calculate the new x and y positions based on velocity and gravity
        x_change += velocity;
        y_change -= 9.8;

        // Bounce the ball off the surface
        if (y < radius) {
            velocity *= bounce_multiplier_squared;
            y_change = 0.0;
            bounce_count++;
        }

        // Update the x and y positions
        x += x_change;
        y += y_change;

        // Print the current position
        printf("(%lf, %lf) ", x, y);

        // Wait for a brief moment to simulate time passing
        printf(" (bounce count: %d)\n", bounce_count);
        fflush(stdout);
        sleep(1);

        // Reset the velocity and bounce multiplier for the next bounce
        velocity *= 0.9;
        bounce_multiplier *= 0.95;
    }

    // Print the final position
    printf("(%lf, %lf) ", x, y);

    return 0;
}