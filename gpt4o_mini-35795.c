//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int speed;
    int position;
    char direction; // 'N', 'S', 'E', 'W'
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, MAX_NAME_LENGTH - 1);
    v->name[MAX_NAME_LENGTH - 1] = '\0';
    v->speed = 0;
    v->position = 0;
    v->direction = 'N'; // Default direction is North
}

void setSpeed(Vehicle *v, int speed) {
    if (speed > MAX_SPEED) {
        v->speed = MAX_SPEED;
    } else if (speed < MIN_SPEED) {
        v->speed = MIN_SPEED;
    } else {
        v->speed = speed;
    }
}

void changeDirection(Vehicle *v, char direction) {
    if (direction == 'N' || direction == 'S' || direction == 'E' || direction == 'W') {
        v->direction = direction;
    } else {
        printf("Invalid direction. Use 'N', 'S', 'E', or 'W'.\n");
    }
}

void moveVehicle(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            v->position += v->speed;
            break;
        case 'S':
            v->position -= v->speed;
            break;
        case 'E':
            v->position += v->speed;
            break;
        case 'W':
            v->position -= v->speed;
            break;
    }
    printf("%s moved %d units to the %c.\n", v->name, v->speed, v->direction);
}

void displayStatus(const Vehicle *v) {
    printf("Vehicle Name: %s\n", v->name);
    printf("Current Speed: %d\n", v->speed);
    printf("Current Position: %d\n", v->position);
    printf("Current Direction: %c\n", v->direction);
}

int main() {
    Vehicle myVehicle;
    initializeVehicle(&myVehicle, "Remote Car");

    int command;
    while (1) {
        printf("\nRemote Control Menu:\n");
        printf("1. Set Speed\n");
        printf("2. Change Direction\n");
        printf("3. Move Vehicle\n");
        printf("4. Display Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &command);

        switch (command) {
            case 1: {
                int speed;
                printf("Enter speed (0-%d): ", MAX_SPEED);
                scanf("%d", &speed);
                setSpeed(&myVehicle, speed);
                break;
            }
            case 2: {
                char dir;
                printf("Enter direction (N/S/E/W): ");
                scanf(" %c", &dir);
                changeDirection(&myVehicle, dir);
                break;
            }
            case 3:
                moveVehicle(&myVehicle);
                break;
            case 4:
                displayStatus(&myVehicle);
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}