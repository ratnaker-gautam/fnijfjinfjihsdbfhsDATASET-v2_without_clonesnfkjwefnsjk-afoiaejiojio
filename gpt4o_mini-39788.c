//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_COMMAND_HISTORY 10

typedef struct {
    int x;
    int y;
    char name[30];
} Robot;

void initializeRobot(Robot* robot, const char* name) {
    robot->x = 0;
    robot->y = 0;
    strncpy(robot->name, name, sizeof(robot->name) - 1);
    robot->name[sizeof(robot->name) - 1] = '\0'; // Ensure null termination
}

void printRobotPosition(Robot* robot) {
    printf("%s is currently at (%d, %d)\n", robot->name, robot->x, robot->y);
}

void moveRobot(Robot* robot, const char* command) {
    if (strcmp(command, "MOVE_UP") == 0) {
        robot->y += 1;
    } else if (strcmp(command, "MOVE_DOWN") == 0) {
        robot->y -= 1;
    } else if (strcmp(command, "MOVE_LEFT") == 0) {
        robot->x -= 1;
    } else if (strcmp(command, "MOVE_RIGHT") == 0) {
        robot->x += 1;
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void printCommandHistory(const char history[MAX_COMMAND_HISTORY][MAX_COMMAND_LENGTH], int count) {
    printf("Command History:\n");
    for (int i = 0; i < count; ++i) {
        printf("%d: %s\n", i + 1, history[i]);
    }
}

int main() {
    Robot myRobot;
    char command[MAX_COMMAND_LENGTH];
    char commandHistory[MAX_COMMAND_HISTORY][MAX_COMMAND_LENGTH];
    int historyCount = 0;

    initializeRobot(&myRobot, "RoboHelper");

    while (1) {
        printRobotPosition(&myRobot);
        printf("Enter command (MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT, HISTORY, QUIT): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "QUIT") == 0) {
            printf("Exiting program...\n");
            break;
        } else if (strcmp(command, "HISTORY") == 0) {
            printCommandHistory(commandHistory, historyCount);
            continue;
        }

        if (historyCount < MAX_COMMAND_HISTORY) {
            strcpy(commandHistory[historyCount], command);
            historyCount++;
        } else {
            // If history is full, shift the history
            for (int i = 1; i < MAX_COMMAND_HISTORY; i++) {
                strcpy(commandHistory[i - 1], commandHistory[i]);
            }
            strcpy(commandHistory[MAX_COMMAND_HISTORY - 1], command);
        }

        moveRobot(&myRobot, command);
    }

    return 0;
}