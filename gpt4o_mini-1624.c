//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define MAX_OBSTACLES 10

// Directions for movement
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Define the vehicle structure
typedef struct {
    int x;
    int y;
} Vehicle;

// Function prototypes
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Vehicle *v);
void placeObstacles(char grid[GRID_SIZE][GRID_SIZE]);
void printGrid(char grid[GRID_SIZE][GRID_SIZE], Vehicle v);
int moveVehicle(char grid[GRID_SIZE][GRID_SIZE], Vehicle *v, int direction);
void simulate(Vehicle *v);

int main() {
    srand(time(0));
    
    Vehicle v;
    char grid[GRID_SIZE][GRID_SIZE];
    
    initializeGrid(grid, &v);
    simulate(&v);

    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], Vehicle *v) {
    // Initialize the grid to empty spaces
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place the vehicle
    v->x = GRID_SIZE / 2;
    v->y = GRID_SIZE / 2;
    grid[v->x][v->y] = 'V';

    // Place obstacles
    placeObstacles(grid);
}

void placeObstacles(char grid[GRID_SIZE][GRID_SIZE]) {
    int obstacles = 0;
    while (obstacles < MAX_OBSTACLES) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;

        // Place an obstacle only if the spot is empty and not where the vehicle is
        if (grid[x][y] == '.' && !(x == GRID_SIZE / 2 && y == GRID_SIZE / 2)) {
            grid[x][y] = '#'; // Represents an obstacle
            obstacles++;
        }
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE], Vehicle v) {
    system("clear"); // Use `system("cls");` for Windows
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\nVehicle Position: (%d, %d)\n", v.x, v.y);
}

int moveVehicle(char grid[GRID_SIZE][GRID_SIZE], Vehicle *v, int direction) {
    int prevX = v->x;
    int prevY = v->y;

    // Calculate new position based on direction
    switch (direction) {
        case UP:    v->x--; break;
        case DOWN:  v->x++; break;
        case LEFT:  v->y--; break;
        case RIGHT: v->y++; break;
        default:    return 0; // Invalid direction
    }

    // Check bounds and obstacles
    if (v->x < 0 || v->x >= GRID_SIZE || v->y < 0 || v->y >= GRID_SIZE || grid[v->x][v->y] == '#') {
        v->x = prevX; // Revert to previous position
        v->y = prevY;
        return 0; // Move failed
    }

    // Update grid
    grid[prevX][prevY] = '.'; // Mark previous position as empty
    grid[v->x][v->y] = 'V';   // Mark new position of the vehicle
    return 1; // Move successful
}

void simulate(Vehicle *v) {
    char grid[GRID_SIZE][GRID_SIZE];
    int direction, success;

    while (1) {
        printGrid(grid, *v);

        printf("Enter direction (0: Up, 1: Down, 2: Left, 3: Right, -1 to Exit): ");
        scanf("%d", &direction);

        if (direction == -1) {
            printf("Exiting simulation.\n");
            break;
        }

        success = moveVehicle(grid, v, direction);
        if (success) {
            printf("Moved successfully!\n");
        } else {
            printf("Move failed! Obstacle encountered or out of bounds.\n");
        }
    }
}