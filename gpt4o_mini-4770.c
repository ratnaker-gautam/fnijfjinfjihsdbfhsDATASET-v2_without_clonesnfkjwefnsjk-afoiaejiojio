//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x, y; // Position of the vehicle
    char direction; // Direction the vehicle is facing: N, S, E, W
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
    v->direction = 'N'; // Start facing North
}

void printGrid(const Vehicle *v) {
    printf("\nVehicle Position: (%d, %d) Facing %c\n", v->x, v->y, v->direction);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->y && j == v->x) {
                printf("[V] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

void moveForward(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            if (v->y > 0) v->y--;
            break;
        case 'S':
            if (v->y < GRID_SIZE - 1) v->y++;
            break;
        case 'E':
            if (v->x < GRID_SIZE - 1) v->x++;
            break;
        case 'W':
            if (v->x > 0) v->x--;
            break;
    }
}

void moveBackward(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            if (v->y < GRID_SIZE - 1) v->y++;
            break;
        case 'S':
            if (v->y > 0) v->y--;
            break;
        case 'E':
            if (v->x > 0) v->x--;
            break;
        case 'W':
            if (v->x < GRID_SIZE - 1) v->x++;
            break;
    }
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
}

void printHelp() {
    printf("Commands:\n");
    printf("  W - Move Forward\n");
    printf("  S - Move Backward\n");
    printf("  A - Turn Left\n");
    printf("  D - Turn Right\n");
    printf("  P - Print Status\n");
    printf("  Q - Quit\n");
}

int main() {
    Vehicle vehicle;
    char command;

    initializeVehicle(&vehicle);
    printHelp();

    do {
        printGrid(&vehicle);
        printf("Enter command: ");
        scanf(" %c", &command);

        switch (command) {
            case 'W':
            case 'w':
                moveForward(&vehicle);
                break;
            case 'S':
            case 's':
                moveBackward(&vehicle);
                break;
            case 'A':
            case 'a':
                turnLeft(&vehicle);
                break;
            case 'D':
            case 'd':
                turnRight(&vehicle);
                break;
            case 'P':
            case 'p':
                printGrid(&vehicle);
                break;
            case 'H':
            case 'h':
                printHelp();
                break;
            case 'Q':
            case 'q':
                printf("Exiting the simulation...\n");
                break;
            default:
                printf("Unknown command!\n");
                break;
        }
    } while (command != 'Q' && command != 'q');

    return 0;
}