//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 20

typedef struct {
    int positionX;
    int positionY;
    char direction;
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->positionX = 0;
    v->positionY = 0;
    v->direction = 'N';  // N for North
}

void printStatus(Vehicle *v) {
    printf("Vehicle Status:\n");
    printf("Position: (%d, %d)\n", v->positionX, v->positionY);
    printf("Direction: %c\n", v->direction);
}

void moveForward(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            v->positionY += 1;
            break;
        case 'S':
            v->positionY -= 1;
            break;
        case 'E':
            v->positionX += 1;
            break;
        case 'W':
            v->positionX -= 1;
            break;
    }
    printf("Moved forward to: (%d, %d)\n", v->positionX, v->positionY);
}

void moveBackward(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            v->positionY -= 1;
            break;
        case 'S':
            v->positionY += 1;
            break;
        case 'E':
            v->positionX -= 1;
            break;
        case 'W':
            v->positionX += 1;
            break;
    }
    printf("Moved backward to: (%d, %d)\n", v->positionX, v->positionY);
}

void turnLeft(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            v->direction = 'W';
            break;
        case 'S':
            v->direction = 'E';
            break;
        case 'E':
            v->direction = 'N';
            break;
        case 'W':
            v->direction = 'S';
            break;
    }
    printf("Turned left. New direction: %c\n", v->direction);
}

void turnRight(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            v->direction = 'E';
            break;
        case 'S':
            v->direction = 'W';
            break;
        case 'E':
            v->direction = 'S';
            break;
        case 'W':
            v->direction = 'N';
            break;
    }
    printf("Turned right. New direction: %c\n", v->direction);
}

void stop(Vehicle *v) {
    printf("Vehicle stopped at position (%d, %d) facing direction %c.\n", v->positionX, v->positionY, v->direction);
}

int main() {
    Vehicle vehicle;
    char command[MAX_COMMAND_LENGTH];

    initializeVehicle(&vehicle);
    printStatus(&vehicle);

    printf("Enter commands (forward, backward, left, right, stop, exit):\n");
    
    while (1) {
        printf("> ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting vehicle simulation.\n");
            break;
        } else if (strcmp(command, "forward") == 0) {
            moveForward(&vehicle);
        } else if (strcmp(command, "backward") == 0) {
            moveBackward(&vehicle);
        } else if (strcmp(command, "left") == 0) {
            turnLeft(&vehicle);
        } else if (strcmp(command, "right") == 0) {
            turnRight(&vehicle);
        } else if (strcmp(command, "stop") == 0) {
            stop(&vehicle);
        } else {
            printf("Unknown command: %s. Please try again.\n", command);
        }

        printStatus(&vehicle);
    }

    return 0;
}