//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Vehicle;

void initializeVehicle(Vehicle *v, int startX, int startY) {
    v->x = startX;
    v->y = startY;
}

void printPosition(const Vehicle *v) {
    printf("Vehicle Position: (%d, %d)\n", v->x, v->y);
}

void moveForward(Vehicle *v) {
    if (v->y < GRID_SIZE - 1) {
        v->y++;
        printf("Moved Forward.\n");
    } else {
        printf("Cannot move Forward. Reached the upper boundary of the grid.\n");
    }
}

void moveBackward(Vehicle *v) {
    if (v->y > 0) {
        v->y--;
        printf("Moved Backward.\n");
    } else {
        printf("Cannot move Backward. Reached the lower boundary of the grid.\n");
    }
}

void moveLeft(Vehicle *v) {
    if (v->x > 0) {
        v->x--;
        printf("Moved Left.\n");
    } else {
        printf("Cannot move Left. Reached the left boundary of the grid.\n");
    }
}

void moveRight(Vehicle *v) {
    if (v->x < GRID_SIZE - 1) {
        v->x++;
        printf("Moved Right.\n");
    } else {
        printf("Cannot move Right. Reached the right boundary of the grid.\n");
    }
}

void printInstructions() {
    printf("\nRemote Control Vehicle Simulation\n");
    printf("Controls:\n");
    printf("  W - Move Forward\n");
    printf("  S - Move Backward\n");
    printf("  A - Move Left\n");
    printf("  D - Move Right\n");
    printf("  P - Print Current Position\n");
    printf("  Q - Quit\n");
}

int main() {
    Vehicle myVehicle;
    char command;

    initializeVehicle(&myVehicle, GRID_SIZE / 2, GRID_SIZE / 2); // Start in the middle of the grid

    printInstructions();
    printPosition(&myVehicle);

    while (1) {
        printf("Enter command: ");
        command = getchar(); // Read a single character from user
        getchar(); // To consume the newline character leftover

        switch (command) {
            case 'W':
            case 'w':
                moveForward(&myVehicle);
                break;
            case 'S':
            case 's':
                moveBackward(&myVehicle);
                break;
            case 'A':
            case 'a':
                moveLeft(&myVehicle);
                break;
            case 'D':
            case 'd':
                moveRight(&myVehicle);
                break;
            case 'P':
            case 'p':
                printPosition(&myVehicle);
                break;
            case 'Q':
            case 'q':
                printf("Exiting simulation.\n");
                exit(0);
                break;
            default:
                printf("Invalid command! Please try again.\n");
        }

        printPosition(&myVehicle);
    }

    return 0;
}