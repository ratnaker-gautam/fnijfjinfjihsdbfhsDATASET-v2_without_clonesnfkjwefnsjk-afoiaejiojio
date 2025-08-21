//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int x;
    int y;
    int angle;
} Point;

int main()
{
    // Define variables
    Point current_pos;
    Point target_pos;
    int distance_travelled = 0;
    float speed = 1.0;
    float angle_to_target = 0.0;

    // Initialize starting position
    current_pos.x = 0;
    current_pos.y = 0;
    current_pos.angle = 0;

    // Set target position
    target_pos.x = 10;
    target_pos.y = 10;
    target_pos.angle = 90;

    // Start simulation
    while (distance_travelled < 20)
    {
        // Calculate distance to target
        distance_travelled += speed;

        // Move forward
        current_pos.x += cos(current_pos.angle) * speed;
        current_pos.y += sin(current_pos.angle) * speed;

        // Update angle to target
        angle_to_target = atan2(target_pos.y - current_pos.y, target_pos.x - current_pos.x);

        // Adjust angle to move towards target
        current_pos.angle = angle_to_target - current_pos.angle;

        // Check for collision
        if (current_pos.x < 0 || current_pos.x > 20 || current_pos.y < 0 || current_pos.y > 20)
        {
            printf("Collision detected!\n");
            break;
        }

        // Check if target reached
        if (distance_travelled >= 20)
        {
            printf("Target reached!\n");
            break;
        }

        // Print current position
        printf("Current position: (%d, %d, %d)\n", current_pos.x, current_pos.y, current_pos.angle);
        printf("Target position: (%d, %d, %d)\n", target_pos.x, target_pos.y, target_pos.angle);
        printf("Distance travelled: %d\n", distance_travelled);
        printf("Angle to target: %f\n", angle_to_target);
        printf("\n");
    }

    return 0;
}