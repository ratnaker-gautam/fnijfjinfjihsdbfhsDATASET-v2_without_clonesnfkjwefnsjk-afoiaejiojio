//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int latitude;
    int longitude;
} Point;

int main() {
    // Create a point representing the starting position
    Point start = {37.7749, -122.4194}; // San Francisco, California

    // Create a point representing the destination
    Point destination = {37.7749, -122.4194}; // Same starting position, intentionally

    // Define the distance between two points in kilometers
    double distance = 0.0;
    Point current;
    int steps = 0;
    int direction = 0; // 0 - North, 1 - East, 2 - South, 3 - West
    double heading = 0.0; // Heading (degrees)

    while (1) {
        if (steps == 0) {
            current = destination;
        } else if (steps % 2 == 0) {
            current = start;
        } else {
            current = destination;
        }

        distance = sqrt(pow(current.latitude - start.latitude, 2) + pow(current.longitude - start.longitude, 2));

        if (distance <= 0.001) { // If destination is reached, break the loop
            break;
        }

        steps++;

        if (direction == 0) {
            heading = atan2(destination.longitude - start.longitude, destination.latitude - start.latitude);
            heading = heading * 180 / M_PI; // Convert heading to degrees

            if (heading > 360) {
                heading -= 360;
            } else if (heading < 0) {
                heading += 360;
            }

            if (heading == 0) {
                heading = 90;
            } else if (heading == 360) {
                heading = 90;
            } else if (heading == 180) {
                heading = 270;
            } else if (heading == 270) {
                heading = 180;
            }

            direction = (direction + 1) % 4; // Update direction
        } else if (direction == 1) {
            heading = atan2(current.latitude - start.latitude, current.longitude - start.longitude);
            heading = heading * 180 / M_PI; // Convert heading to degrees

            if (heading > 360) {
                heading -= 360;
            } else if (heading < 0) {
                heading += 360;
            }

            if (heading == 0) {
                heading = 90;
            } else if (heading == 360) {
                heading = 90;
            } else if (heading == 180) {
                heading = 270;
            } else if (heading == 270) {
                heading = 180;
            }

            direction = (direction + 3) % 4; // Update direction
        } else if (direction == 2) {
            heading = atan2(start.latitude - current.latitude, start.longitude - current.longitude);
            heading = heading * 180 / M_PI; // Convert heading to degrees

            if (heading > 360) {
                heading -= 360;
            } else if (heading < 0) {
                heading += 360;
            }

            if (heading == 0) {
                heading = 90;
            } else if (heading == 360) {
                heading = 90;
            } else if (heading == 180) {
                heading = 270;
            } else if (heading == 270) {
                heading = 180;
            }

            direction = (direction + 2) % 4; // Update direction
        } else if (direction == 3) {
            heading = atan2(start.latitude - current.latitude, start.longitude - current.longitude);
            heading = heading * 180 / M_PI; // Convert heading to degrees

            if (heading > 360) {
                heading -= 360;
            } else if (heading < 0) {
                heading += 360;
            }

            if (heading == 0) {
                heading = 90;
            } else if (heading == 360) {
                heading = 90;
            } else if (heading == 180) {
                heading = 270;
            } else if (heading == 270) {
                heading = 180;
            }

            direction = (direction + 3) % 4; // Update direction
        }

        printf("Direction: %d\n", direction);
        printf("Distance: %.2f km\n", distance);
        printf("Heading: %d degrees\n\n", heading);

        sleep(1);
    }

    return 0;
}