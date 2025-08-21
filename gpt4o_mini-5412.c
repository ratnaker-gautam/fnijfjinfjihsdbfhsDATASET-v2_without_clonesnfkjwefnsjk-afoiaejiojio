//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP,
    UNKNOWN
} Command;

void printWelcomeMessage() {
    printf("Welcome to the Robot Movement Control Program!\n");
    printf("Available commands:\n");
    printf("1. forward - Move the robot forward.\n");
    printf("2. backward - Move the robot backward.\n");
    printf("3. left - Turn the robot left.\n");
    printf("4. right - Turn the robot right.\n");
    printf("5. stop - Stop the robot.\n");
    printf("6. exit - Exit the program.\n");
}

void executeCommand(Command cmd) {
    switch (cmd) {
        case FORWARD:
            printf("Robot is moving forward...\n");
            // Add code to send signal to move forward
            break;
        case BACKWARD:
            printf("Robot is moving backward...\n");
            // Add code to send signal to move backward
            break;
        case LEFT:
            printf("Robot is turning left...\n");
            // Add code to send signal to turn left
            break;
        case RIGHT:
            printf("Robot is turning right...\n");
            // Add code to send signal to turn right
            break;
        case STOP:
            printf("Robot has stopped.\n");
            // Add code to send signal to stop
            break;
        default:
            printf("Unknown command! Please try again.\n");
            break;
    }
}

Command parseCommand(const char* input) {
    if (strcmp(input, "forward") == 0) {
        return FORWARD;
    } else if (strcmp(input, "backward") == 0) {
        return BACKWARD;
    } else if (strcmp(input, "left") == 0) {
        return LEFT;
    } else if (strcmp(input, "right") == 0) {
        return RIGHT;
    } else if (strcmp(input, "stop") == 0) {
        return STOP;
    } else {
        return UNKNOWN;
    }
}

int main() {
    char input[50];
    Command cmd;

    printWelcomeMessage();

    while (1) {
        printf("\nEnter command: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        cmd = parseCommand(input);

        if (cmd == UNKNOWN) {
            if (strcmp(input, "exit") == 0) {
                printf("Exiting the program. Goodbye!\n");
                break;
            }
        }

        executeCommand(cmd);
        usleep(500000); // Simulate a delay for robot movement feedback
    }

    return 0;
}