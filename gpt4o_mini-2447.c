//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10

enum Direction {NORTH, EAST, SOUTH, WEST};

typedef struct {
    int x;
    int y;
    enum Direction direction;
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
    v->direction = NORTH;
}

void displayGrid(Vehicle v) {
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            if (i == v.y && j == v.x) {
                printf("V ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Vehicle position: (%d, %d) facing %d\n", v.x, v.y, v.direction);
}

void moveForward(Vehicle *v) {
    switch (v->direction) {
        case NORTH:
            if (v->y > 0) v->y--;
            break;
        case EAST:
            if (v->x < GRID_SIZE - 1) v->x++;
            break;
        case SOUTH:
            if (v->y < GRID_SIZE - 1) v->y++;
            break;
        case WEST:
            if (v->x > 0) v->x--;
            break;
    }
}

void turnLeft(Vehicle *v) {
    v->direction = (v->direction + 3) % 4; // Turn left
}

void turnRight(Vehicle *v) {
    v->direction = (v->direction + 1) % 4; // Turn right
}

void simulateVehicle() {
    Vehicle v;
    initializeVehicle(&v);
    char command;

    printf("Remote Control Vehicle Simulation\n");
    printf("Commands: \n");
    printf("    'w' - Move Forward\n");
    printf("    'a' - Turn Left\n");
    printf("    'd' - Turn Right\n");
    printf("    'q' - Quit\n");
    
    while (1) {
        displayGrid(v);
        printf("Enter command: ");
        command = getchar();
        getchar(); // Consume the newline character

        switch (command) {
            case 'w':
                moveForward(&v);
                break;
            case 'a':
                turnLeft(&v);
                break;
            case 'd':
                turnRight(&v);
                break;
            case 'q':
                printf("Exiting simulation.\n");
                return;
            default:
                printf("Invalid command!\n");
        }
        printf("\n");
        sleep(1); // Pause for visual clarity
    }
}

int main() {
    simulateVehicle();
    return 0;
}