//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GRID_SIZE 5
#define START_POS {0, 0}
#define EMPTY_SPACE ' '
#define VEHICLE 'V'

typedef struct {
    int x, y;
    char direction; // 'N' for North, 'E' for East, 'S' for South, 'W' for West
} Vehicle;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], Vehicle *vehicle) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY_SPACE;
        }
    }
    grid[vehicle->x][vehicle->y] = VEHICLE;
}

void display_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\n--- Vehicle Simulation ---\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("-------------------------\n");
}

void move_vehicle(Vehicle *vehicle, char grid[GRID_SIZE][GRID_SIZE], char direction) {
    grid[vehicle->x][vehicle->y] = EMPTY_SPACE;
    
    switch (direction) {
        case 'F': // Move forward
            if(vehicle->direction == 'N' && vehicle->x > 0) vehicle->x--;
            else if(vehicle->direction == 'E' && vehicle->y < GRID_SIZE - 1) vehicle->y++;
            else if(vehicle->direction == 'S' && vehicle->x < GRID_SIZE - 1) vehicle->x++;
            else if(vehicle->direction == 'W' && vehicle->y > 0) vehicle->y--;
            break;
        case 'B': // Move backward
            if(vehicle->direction == 'N' && vehicle->x < GRID_SIZE - 1) vehicle->x++;
            else if(vehicle->direction == 'E' && vehicle->y > 0) vehicle->y--;
            else if(vehicle->direction == 'S' && vehicle->x > 0) vehicle->x--;
            else if(vehicle->direction == 'W' && vehicle->y < GRID_SIZE - 1) vehicle->y++;
            break;
    }
    
    grid[vehicle->x][vehicle->y] = VEHICLE;
}

void turn_vehicle(Vehicle *vehicle, char turn) {
    if (turn == 'L') {
        vehicle->direction = (vehicle->direction == 'N') ? 'W' :
                             (vehicle->direction == 'W') ? 'S' :
                             (vehicle->direction == 'S') ? 'E' : 'N';
    } else if (turn == 'R') {
        vehicle->direction = (vehicle->direction == 'N') ? 'E' :
                             (vehicle->direction == 'E') ? 'S' :
                             (vehicle->direction == 'S') ? 'W' : 'N';
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Vehicle vehicle = {0, 0, 'N'}; // Start position and facing North
    char command[10];

    initialize_grid(grid, &vehicle);
    display_grid(grid);

    while (1) {
        printf("Enter command (F: Forward, B: Backward, L: Left, R: Right, Q: Quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "Q") == 0) {
            printf("Quitting the simulation. Goodbye!\n");
            break;
        }

        if (strcmp(command, "F") == 0 || strcmp(command, "B") == 0) {
            move_vehicle(&vehicle, grid, command[0]);
        } else if (strcmp(command, "L") == 0 || strcmp(command, "R") == 0) {
            turn_vehicle(&vehicle, command[0]);
        } else {
            printf("Invalid command. Please try again.\n");
            continue;
        }

        display_grid(grid);
        usleep(500000); // Sleep for half a second for better readability
    }

    return 0;
}