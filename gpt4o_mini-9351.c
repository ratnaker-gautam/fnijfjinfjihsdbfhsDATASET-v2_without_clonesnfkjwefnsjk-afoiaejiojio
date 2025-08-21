//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char grid[GRID_SIZE][GRID_SIZE];
} Vehicle;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void placeVehicle(Vehicle *vehicle) {
    vehicle->pos.x = GRID_SIZE / 2;
    vehicle->pos.y = GRID_SIZE / 2;
    vehicle->grid[vehicle->pos.x][vehicle->pos.y] = 'V';
}

void displayGrid(Vehicle *vehicle) {
    system("clear"); // Clear the console
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", vehicle->grid[i][j]);
        }
        printf("\n");
    }
}

void updateGrid(Vehicle *vehicle) {
    // Reset vehicle's position on the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (vehicle->grid[i][j] == 'V') {
                vehicle->grid[i][j] = '.';
            }
        }
    }
    // Set new vehicle position
    vehicle->grid[vehicle->pos.x][vehicle->pos.y] = 'V';
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void moveVehicle(Vehicle *vehicle, char direction) {
    switch (direction) {
        case 'w': // Move up
            if (vehicle->pos.x > 0) vehicle->pos.x--;
            break;
        case 's': // Move down
            if (vehicle->pos.x < GRID_SIZE - 1) vehicle->pos.x++;
            break;
        case 'a': // Move left
            if (vehicle->pos.y > 0) vehicle->pos.y--;
            break;
        case 'd': // Move right
            if (vehicle->pos.y < GRID_SIZE - 1) vehicle->pos.y++;
            break;
        case 'q': // Quit
            exit(0);
            break;
        default:
            printf("Invalid Input!\n");
            break;
    }
}

int main() {
    Vehicle vehicle;
    initializeGrid(vehicle.grid);
    placeVehicle(&vehicle);

    char command;
    while (1) {
        displayGrid(&vehicle);
        command = getch();
        moveVehicle(&vehicle, command);
        updateGrid(&vehicle);
    }

    return 0;
}