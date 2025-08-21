//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: real-life
#include <stdio.h>
#include <math.h>

#define DEGREES_TO_RADIANS(x) ((x) * (M_PI / 180))
#define RADIANS_TO_DEGREES(x) ((x) * (180 / M_PI))

int main() {
    // Define the robot's starting position
    int x = 0;
    int y = 0;

    // Define the robot's movement parameters
    int speed = 1;
    int turn_speed = 1;
    int turn_angle = 0;

    // Move the robot forward for 5 seconds
    for (int i = 0; i < 5; i++) {
        // Convert the turn_angle to radians
        float turn_radians = DEGREES_TO_RADIANS(turn_angle);

        // Calculate the new position based on the current position and the turn angle
        int new_x = x + speed * cos(turn_radians);
        int new_y = y + speed * sin(turn_radians);

        // Check if the robot has reached the edge of the room
        if (new_x >= 1000 || new_x <= 0 || new_y >= 1000 || new_y <= 0) {
            // If so, stop the robot and reset the turn angle
            turn_angle = 0;
            break;
        }

        // Move the robot to the new position
        x = new_x;
        y = new_y;

        // Wait for a second before the next move
        sleep(1);
    }

    // Move the robot in a circle for 5 seconds
    for (int i = 0; i < 5; i++) {
        // Convert the turn_angle to radians
        float turn_radians = DEGREES_TO_RADIANS(turn_angle);

        // Calculate the new position based on the current position and the turn angle
        int new_x = x + speed * cos(turn_radians);
        int new_y = y + speed * sin(turn_radians);

        // Check if the robot has reached the edge of the room
        if (new_x >= 1000 || new_x <= 0 || new_y >= 1000 || new_y <= 0) {
            // If so, stop the robot and reset the turn angle
            turn_angle = 0;
            break;
        }

        // Move the robot to the new position
        x = new_x;
        y = new_y;

        // Wait for a second before the next move
        sleep(1);
    }

    // Stop the robot
    speed = 0;

    // Print the robot's final position
    printf("Robot's final position: (%d, %d)\n", x, y);

    return 0;
}