//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Define the robot's position and orientation
    int x = 0, y = 0, theta = 0;

    // Define the robot's movement parameters
    int speed = 1;
    int turn_rate = 1;

    // Define the robot's sensors
    int proximity_sensors[8];
    int light_sensors[8];

    // Define the robot's behavior
    while (1) {
        // Get the robot's sensor data
        for (int i = 0; i < 8; i++) {
            proximity_sensors[i] = rand() % 100;
            light_sensors[i] = rand() % 100;
        }

        // Check if the robot is too close to an object
        for (int i = 0; i < 8; i++) {
            if (proximity_sensors[i] < 10) {
                // Turn away from the object
                theta += turn_rate;
            }
        }

        // Check if the robot is in a dark area
        int light_sum = 0;
        for (int i = 0; i < 8; i++) {
            light_sum += light_sensors[i];
        }
        if (light_sum < 100) {
            // Turn towards the light
            theta -= turn_rate;
        }

        // Move the robot forward
        x += speed * cos(theta);
        y += speed * sin(theta);

        // Print the robot's position and orientation
        printf("Robot position: (%d, %d)\n", x, y);
        printf("Robot orientation: %d\n", theta);
    }

    return 0;
}