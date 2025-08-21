//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 100
#define NUM_COMMANDS 5

enum Movement { FORWARD, BACKWARD, LEFT, RIGHT, STOP };

struct Robot {
    enum Movement lastCommand;
    int speed;
};

void executeCommand(struct Robot *robot, enum Movement command) {
    robot->lastCommand = command;
    switch (command) {
        case FORWARD:
            printf("Robot is moving forward at speed %d.\n", robot->speed);
            break;
        case BACKWARD:
            printf("Robot is moving backward at speed %d.\n", robot->speed);
            break;
        case LEFT:
            printf("Robot is turning left at speed %d.\n", robot->speed);
            break;
        case RIGHT:
            printf("Robot is turning right at speed %d.\n", robot->speed);
            break;
        case STOP:
            printf("Robot has stopped.\n");
            break;
    }
}

void setSpeed(struct Robot *robot, int speed) {
    if (speed < 0 || speed > 100) {
        printf("Invalid speed. Please set a speed between 0 and 100.\n");
    } else {
        robot->speed = speed;
        printf("Robot speed set to %d.\n", robot->speed);
    }
}

void signalHandler(int signal) {
    if (signal == SIGINT) {
        printf("\nMotor control interrupted. Stopping the robot.\n");
        exit(0);
    }
}

void displayInstructions() {
    printf("Available commands:\n");
    printf("1. forward <speed>\n");
    printf("2. backward <speed>\n");
    printf("3. left\n");
    printf("4. right\n");
    printf("5. stop\n");
    printf("6. set <speed>\n");
    printf("7. exit\n");
}

int main(void) {
    struct Robot myRobot;
    myRobot.speed = 0;
    myRobot.lastCommand = STOP;

    signal(SIGINT, signalHandler); 

    char command[MAX_COMMAND_LENGTH];
    displayInstructions();

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        char *token = strtok(command, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "forward") == 0) {
            token = strtok(NULL, " ");
            if (token) {
                setSpeed(&myRobot, atoi(token));
            }
            executeCommand(&myRobot, FORWARD);
        } else if (strcmp(token, "backward") == 0) {
            token = strtok(NULL, " ");
            if (token) {
                setSpeed(&myRobot, atoi(token));
            }
            executeCommand(&myRobot, BACKWARD);
        } else if (strcmp(token, "left") == 0) {
            executeCommand(&myRobot, LEFT);
        } else if (strcmp(token, "right") == 0) {
            executeCommand(&myRobot, RIGHT);
        } else if (strcmp(token, "stop") == 0) {
            executeCommand(&myRobot, STOP);
        } else if (strcmp(token, "set") == 0) {
            token = strtok(NULL, " ");
            if (token) {
                setSpeed(&myRobot, atoi(token));
            }
        } else if (strcmp(token, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }
    
    return 0;
}