//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define NUM_DRONES 5
#define OBSTACLES 30

typedef struct {
    int x, y;
    char symbol;
} Drone;

typedef struct {
    int x, y;
} Obstacle;

void initialize_drones(Drone drones[], int num_drones) {
    for (int i = 0; i < num_drones; i++) {
        drones[i].x = rand() % GRID_SIZE;
        drones[i].y = rand() % GRID_SIZE;
        drones[i].symbol = 'D'; // Represents a drone
    }
}

void initialize_obstacles(Obstacle obstacles[], int num_obstacles) {
    for (int i = 0; i < num_obstacles; i++) {
        obstacles[i].x = rand() % GRID_SIZE;
        obstacles[i].y = rand() % GRID_SIZE;
    }
}

void display_grid(Drone drones[], int num_drones, Obstacle obstacles[], int num_obstacles) {
    char grid[GRID_SIZE][GRID_SIZE];

    // Clear grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.'; // Empty space
        }
    }

    // Place obstacles
    for (int i = 0; i < num_obstacles; i++) {
        grid[obstacles[i].y][obstacles[i].x] = 'X'; // Represents an obstacle
    }

    // Place drones
    for (int i = 0; i < num_drones; i++) {
        grid[drones[i].y][drones[i].x] = drones[i].symbol;
    }

    // Print grid
    printf("\nCity Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void move_drones(Drone drones[], int num_drones, Obstacle obstacles[], int num_obstacles) {
    for (int i = 0; i < num_drones; i++) {
        int direction = rand() % 4; // 0: Up, 1: Down, 2: Left, 3: Right

        int new_x = drones[i].x;
        int new_y = drones[i].y;

        switch (direction) {
            case 0: new_y = (new_y > 0) ? new_y - 1 : new_y; break; // Move Up
            case 1: new_y = (new_y < GRID_SIZE - 1) ? new_y + 1 : new_y; break; // Move Down
            case 2: new_x = (new_x > 0) ? new_x - 1 : new_x; break; // Move Left
            case 3: new_x = (new_x < GRID_SIZE - 1) ? new_x + 1 : new_x; break; // Move Right
        }

        // Check if the new position is an obstacle
        int collision = 0;
        for (int j = 0; j < num_obstacles; j++) {
            if (new_x == obstacles[j].x && new_y == obstacles[j].y) {
                collision = 1; // Collision detected
                break;
            }
        }

        if (!collision) { // If no collision, update drone's position
            drones[i].x = new_x;
            drones[i].y = new_y;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random numbers
    Drone drones[NUM_DRONES];
    Obstacle obstacles[OBSTACLES];

    initialize_drones(drones, NUM_DRONES);
    initialize_obstacles(obstacles, OBSTACLES);

    for (int step = 0; step < 20; step++) { // Simulate 20 steps
        display_grid(drones, NUM_DRONES, obstacles, OBSTACLES);
        move_drones(drones, NUM_DRONES, obstacles, OBSTACLES);
        printf("Step %d complete.\n", step + 1);
        usleep(500000); // Wait for 0.5 second to better visualize the grid
    }

    return 0;
}