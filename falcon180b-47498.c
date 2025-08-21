//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define VELOCITY 1.0
#define RADIUS 0.2
#define DISTANCE_THRESHOLD 0.1
#define ANGLE_THRESHOLD 0.1
#define MOVEMENT_INTERVAL 0.05

int main() {
    double x = 0, y = 0, theta = 0, distance = 0, angle = 0;
    double vx = 0, vy = 0, omega = 0;
    double t = 0;
    double dt = MOVEMENT_INTERVAL;

    srand(time(NULL));

    while (1) {
        t += dt;

        // Calculate distance to target
        distance = sqrt(pow(x - 1, 2) + pow(y - 1, 2));

        // Calculate angle to target
        angle = atan2(y - 1, x - 1);

        // Calculate velocity
        vx = VELOCITY * cos(theta);
        vy = VELOCITY * sin(theta);

        // Calculate angular velocity
        omega = (RADIUS / DISTANCE_THRESHOLD) * (angle - theta);

        // Update robot position
        x += vx * dt;
        y += vy * dt;
        theta += omega * dt;

        // Check if robot has reached target
        if (distance < DISTANCE_THRESHOLD && fabs(angle - theta) < ANGLE_THRESHOLD) {
            printf("Robot has reached target!\n");
            break;
        }
    }

    return 0;
}