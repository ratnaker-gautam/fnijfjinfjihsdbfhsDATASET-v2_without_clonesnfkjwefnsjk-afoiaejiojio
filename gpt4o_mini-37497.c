//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10
#define COMMAND_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char name[20];
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name, int startX, int startY) {
    strncpy(v->name, name, sizeof(v->name) - 1);
    v->pos.x = startX;
    v->pos.y = startY;
}

void displayGrid(Vehicle *v) {
    printf("Current Position of %s: (%d, %d)\n", v->name, v->pos.x, v->pos.y);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == v->pos.y && j == v->pos.x) {
                printf("[V] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

void moveVehicle(Vehicle *v, const char *command) {
    if (strcmp(command, "up") == 0 && v->pos.y > 0) {
        v->pos.y--;
    } else if (strcmp(command, "down") == 0 && v->pos.y < GRID_SIZE - 1) {
        v->pos.y++;
    } else if (strcmp(command, "left") == 0 && v->pos.x > 0) {
        v->pos.x--;
    } else if (strcmp(command, "right") == 0 && v->pos.x < GRID_SIZE - 1) {
        v->pos.x++;
    } else {
        printf("Invalid move!\n");
    }
}

void processCommands(Vehicle *v) {
    char command[COMMAND_SIZE];

    while (1) {
        printf("Enter command (up, down, left, right, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation...\n");
            break;
        }

        moveVehicle(v, command);
        displayGrid(v);
    }
}

int main() {
    Vehicle myVehicle;
    initializeVehicle(&myVehicle, "Rover", 0, 0);

    displayGrid(&myVehicle);
    processCommands(&myVehicle);

    return 0;
}