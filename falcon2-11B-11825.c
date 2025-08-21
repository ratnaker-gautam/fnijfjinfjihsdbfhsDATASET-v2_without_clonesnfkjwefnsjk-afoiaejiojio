//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    int speed = 0;
    int direction = 0;
    int takeoff = 0;
    int land = 0;

    while (1) {
        char command = getchar();
        switch (command) {
            case 'w':
                if (takeoff == 0) {
                    printf("Taking off...\n");
                    takeoff = 1;
                }
                break;
            case's':
                if (takeoff == 1) {
                    printf("Landing...\n");
                    land = 1;
                }
                break;
            case 'a':
                if (direction == 0) {
                    printf("Turning left...\n");
                    direction = -1;
                } else if (direction == 1) {
                    printf("Turning right...\n");
                    direction = 1;
                }
                break;
            case 'd':
                if (direction == -1) {
                    printf("Turning left...\n");
                    direction = 0;
                } else if (direction == 1) {
                    printf("Turning right...\n");
                    direction = 0;
                }
                break;
            case 'q':
                if (land == 1) {
                    printf("Landing...\n");
                    land = 0;
                } else if (takeoff == 1) {
                    printf("Taking off...\n");
                    takeoff = 0;
                }
                break;
            case 'e':
                printf("Moving forward...\n");
                speed = 1;
                break;
            case 'f':
                printf("Moving backward...\n");
                speed = -1;
                break;
            case 'r':
                printf("Resetting...\n");
                speed = 0;
                direction = 0;
                takeoff = 0;
                land = 0;
                break;
            default:
                printf("Invalid command\n");
                break;
        }
    }
    return 0;
}