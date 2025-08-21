//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define robot movement directions
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP,
    NOTHING
} Direction;

// Function to simulate robot movement
void move_robot(Direction direction) {
    switch(direction) {
        case FORWARD:
            printf("Robot moves forward.\n");
            break;
        case BACKWARD:
            printf("Robot moves backward.\n");
            break;
        case LEFT:
            printf("Robot turns left.\n");
            break;
        case RIGHT:
            printf("Robot turns right.\n");
            break;
        case STOP:
            printf("Robot stops.\n");
            break;
        default:
            printf("Robot is idle.\n");
            break;
    }
    usleep(500000); // Sleep for half a second to simulate delay in movement
}

// Function to read user input for robot control
Direction get_user_input() {
    char input[10];
    printf("Enter command (w/a/s/d for movement, q to quit): ");
    fgets(input, sizeof(input), stdin);

    if (input[0] == 'w') return FORWARD;
    if (input[0] == 's') return BACKWARD;
    if (input[0] == 'a') return LEFT;
    if (input[0] == 'd') return RIGHT;
    if (input[0] == 'q') return STOP;

    return NOTHING; // If no command matched
}

// Main function where the program starts
int main() {
    printf("Welcome to the Robot Movement Simulator!\n");
    printf("Control the robot with the following commands:\n");
    printf("w - Move Forward\n");
    printf("s - Move Backward\n");
    printf("a - Turn Left\n");
    printf("d - Turn Right\n");
    printf("q - Stop and Exit\n");

    Direction direction = NOTHING;

    while (1) {
        direction = get_user_input(); // Read command from user
        if (direction == STOP) {
            move_robot(STOP);
            printf("Exiting Robot Movement Simulator. Goodbye!\n");
            break; // Exit the loop and terminate program
        }
        move_robot(direction); // Move the robot based on the user command
    }

    return 0; // Successful execution
}