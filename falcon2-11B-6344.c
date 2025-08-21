//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

int main() {
    char robot[MAX_LENGTH];
    int i, length, temp;
    char command[MAX_LENGTH];
    char direction[MAX_LENGTH];
    char speed[MAX_LENGTH];

    printf("Enter command: ");
    fgets(command, MAX_LENGTH, stdin);

    printf("Enter direction: ");
    fgets(direction, MAX_LENGTH, stdin);

    printf("Enter speed: ");
    fgets(speed, MAX_LENGTH, stdin);

    length = strlen(command);
    if (length < 1) {
        printf("Invalid command.\n");
        return 1;
    }

    temp = strlen(direction);
    if (temp < 1) {
        printf("Invalid direction.\n");
        return 1;
    }

    temp = strlen(speed);
    if (temp < 1) {
        printf("Invalid speed.\n");
        return 1;
    }

    printf("Command: %s\n", command);
    printf("Direction: %s\n", direction);
    printf("Speed: %s\n", speed);

    if (strcmp(command, "MOVE") == 0) {
        if (strcmp(direction, "FORWARD") == 0) {
            if (strcmp(speed, "FAST") == 0) {
                printf("Moving forward at fast speed.\n");
            } else if (strcmp(speed, "MEDIUM") == 0) {
                printf("Moving forward at medium speed.\n");
            } else if (strcmp(speed, "SLOW") == 0) {
                printf("Moving forward at slow speed.\n");
            } else {
                printf("Invalid speed.\n");
            }
        } else if (strcmp(direction, "BACKWARD") == 0) {
            if (strcmp(speed, "FAST") == 0) {
                printf("Moving backward at fast speed.\n");
            } else if (strcmp(speed, "MEDIUM") == 0) {
                printf("Moving backward at medium speed.\n");
            } else if (strcmp(speed, "SLOW") == 0) {
                printf("Moving backward at slow speed.\n");
            } else {
                printf("Invalid speed.\n");
            }
        } else if (strcmp(direction, "LEFT") == 0) {
            if (strcmp(speed, "FAST") == 0) {
                printf("Moving left at fast speed.\n");
            } else if (strcmp(speed, "MEDIUM") == 0) {
                printf("Moving left at medium speed.\n");
            } else if (strcmp(speed, "SLOW") == 0) {
                printf("Moving left at slow speed.\n");
            } else {
                printf("Invalid speed.\n");
            }
        } else if (strcmp(direction, "RIGHT") == 0) {
            if (strcmp(speed, "FAST") == 0) {
                printf("Moving right at fast speed.\n");
            } else if (strcmp(speed, "MEDIUM") == 0) {
                printf("Moving right at medium speed.\n");
            } else if (strcmp(speed, "SLOW") == 0) {
                printf("Moving right at slow speed.\n");
            } else {
                printf("Invalid speed.\n");
            }
        } else {
            printf("Invalid direction.\n");
        }
    } else if (strcmp(command, "STOP") == 0) {
        printf("Stopping robot.\n");
    } else {
        printf("Invalid command.\n");
    }

    return 0;
}