//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_PATH_LENGTH 100

typedef struct {
    int x;
    int y;
    char name[20];
} Robot;

void initializeRobot(Robot *robot, const char *name) {
    robot->x = 0;
    robot->y = 0;
    strncpy(robot->name, name, sizeof(robot->name) - 1);
    robot->name[sizeof(robot->name) - 1] = '\0';
}

void displayPosition(Robot *robot) {
    printf("%s's current position: (%d, %d)\n", robot->name, robot->x, robot->y);
}

void moveForward(Robot *robot, int distance) {
    robot->y += distance;
    printf("%s moves forward by %d units.\n", robot->name, distance);
}

void moveBackward(Robot *robot, int distance) {
    robot->y -= distance;
    printf("%s moves backward by %d units.\n", robot->name, distance);
}

void moveLeft(Robot *robot, int distance) {
    robot->x -= distance;
    printf("%s moves left by %d units.\n", robot->name, distance);
}

void moveRight(Robot *robot, int distance) {
    robot->x += distance;
    printf("%s moves right by %d units.\n", robot->name, distance);
}

void parseCommand(Robot *robot, const char *command) {
    char action[MAX_COMMAND_LENGTH];
    int distance;

    if (sscanf(command, "%s %d", action, &distance) == 2) {
        if (strcmp(action, "move_forward") == 0) {
            moveForward(robot, distance);
        } else if (strcmp(action, "move_backward") == 0) {
            moveBackward(robot, distance);
        } else if (strcmp(action, "move_left") == 0) {
            moveLeft(robot, distance);
        } else if (strcmp(action, "move_right") == 0) {
            moveRight(robot, distance);
        } else {
            printf("Unknown command: %s\n", action);
        }
    } else {
        printf("Invalid command format. Use <action> <distance>\n");
    }
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int main() {
    Robot myRobot;
    char command[MAX_COMMAND_LENGTH];
    
    initializeRobot(&myRobot, "AdaBot");

    printf("Welcome to the Robot Movement Control Program!\n");
    printf("Commands:\n");
    printf(" - move_forward <distance>\n");
    printf(" - move_backward <distance>\n");
    printf(" - move_left <distance>\n");
    printf(" - move_right <distance>\n");
    printf("Type 'exit' to terminate the program.\n");

    while (1) {
        displayPosition(&myRobot);
        printf("Enter command: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("Error reading input. Please try again.\n");
            continue;
        }

        // Remove trailing newline from fgets
        command[strcspn(command, "\n")] = 0;  

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the program. Bye!\n");
            break;
        }

        parseCommand(&myRobot, command);
        usleep(500000); // Sleep for 0.5 seconds to simulate a delay in movement
    }

    return 0;
}