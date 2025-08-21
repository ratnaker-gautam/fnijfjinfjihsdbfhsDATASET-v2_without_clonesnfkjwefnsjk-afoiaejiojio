//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define robot movement commands
#define MOVE_FORWARD 'w'
#define MOVE_BACKWARD 's'
#define TURN_LEFT 'a'
#define TURN_RIGHT 'd'
#define STOP 'x'
#define QUIT 'q'

// Function to simulate robot movement
void move_robot(char command) {
    switch(command) {
        case MOVE_FORWARD:
            printf("Robot is moving forward.\n");
            break;
        case MOVE_BACKWARD:
            printf("Robot is moving backward.\n");
            break;
        case TURN_LEFT:
            printf("Robot is turning left.\n");
            break;
        case TURN_RIGHT:
            printf("Robot is turning right.\n");
            break;
        case STOP:
            printf("Robot has stopped.\n");
            break;
        default:
            printf("Unknown command!\n");
    }
}

// Function to display controls
void display_controls() {
    printf("Control the robot using the following commands:\n");
    printf("Press 'w' to move forward\n");
    printf("Press 's' to move backward\n");
    printf("Press 'a' to turn left\n");
    printf("Press 'd' to turn right\n");
    printf("Press 'x' to stop\n");
    printf("Press 'q' to quit\n");
}

// Main function
int main() {
    char command;
    display_controls();

    // Infinite loop for robot control until quit command is given
    while (1) {
        printf("Enter command: ");
        command = getchar();
        getchar(); // Capture the newline character

        switch(command) {
            case MOVE_FORWARD:
            case MOVE_BACKWARD:
            case TURN_LEFT:
            case TURN_RIGHT:
            case STOP:
                move_robot(command);
                break;
            case QUIT:
                printf("Quitting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid command, please try again.\n");
        }

        // Simulate a delay for realistic movement
        sleep(1);
    }

    return 0;
}