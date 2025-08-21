//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_OBSTACLES 10
#define NUM_ITEMS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int collectedItems;
} Vehicle;

typedef struct {
    Position pos;
} Obstacle;

typedef struct {
    Position pos;
} Item;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], Vehicle *vehicle, Obstacle obstacles[], Item items[]) {
    // Initialize grid with empty spaces
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place vehicle at random position
    vehicle->pos.x = rand() % GRID_SIZE;
    vehicle->pos.y = rand() % GRID_SIZE;
    grid[vehicle->pos.x][vehicle->pos.y] = 'V';
    vehicle->collectedItems = 0;

    // Place obstacles
    for(int i = 0; i < NUM_OBSTACLES; i++) {
        obstacles[i].pos.x = rand() % GRID_SIZE;
        obstacles[i].pos.y = rand() % GRID_SIZE;
        while(grid[obstacles[i].pos.x][obstacles[i].pos.y] != '.') {
            obstacles[i].pos.x = rand() % GRID_SIZE;
            obstacles[i].pos.y = rand() % GRID_SIZE;
        }
        grid[obstacles[i].pos.x][obstacles[i].pos.y] = 'X';
    }

    // Place items
    for(int i = 0; i < NUM_ITEMS; i++) {
        items[i].pos.x = rand() % GRID_SIZE;
        items[i].pos.y = rand() % GRID_SIZE;
        while(grid[items[i].pos.x][items[i].pos.y] != '.') {
            items[i].pos.x = rand() % GRID_SIZE;
            items[i].pos.y = rand() % GRID_SIZE;
        }
        grid[items[i].pos.x][items[i].pos.y] = 'I';
    }
}

void print_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int move_vehicle(Vehicle *vehicle, char grid[GRID_SIZE][GRID_SIZE], char direction) {
    Position new_pos = vehicle->pos;

    switch(direction) {
        case 'w': // Move up
            new_pos.x--;
            break;
        case 's': // Move down
            new_pos.x++;
            break;
        case 'a': // Move left
            new_pos.y--;
            break;
        case 'd': // Move right
            new_pos.y++;
            break;
        default:
            printf("Invalid movement command!\n");
            return 0;
    }

    // Check bounds
    if(new_pos.x < 0 || new_pos.x >= GRID_SIZE || new_pos.y < 0 || new_pos.y >= GRID_SIZE) {
        printf("Cannot move out of bounds!\n");
        return 0;
    }

    // Check for obstacles
    if(grid[new_pos.x][new_pos.y] == 'X') {
        printf("Obstacle encountered! Cannot move.\n");
        return 0;
    }

    // Collect item if present
    if(grid[new_pos.x][new_pos.y] == 'I') {
        vehicle->collectedItems++;
        printf("Item collected! Total items: %d\n", vehicle->collectedItems);
    }

    // Move vehicle
    grid[vehicle->pos.x][vehicle->pos.y] = '.';
    vehicle->pos = new_pos;
    grid[vehicle->pos.x][vehicle->pos.y] = 'V';

    return 1;
}

int main() {
    srand(time(NULL));
    char grid[GRID_SIZE][GRID_SIZE];
    Vehicle vehicle;
    Obstacle obstacles[NUM_OBSTACLES];
    Item items[NUM_ITEMS];

    initialize_grid(grid, &vehicle, obstacles, items);

    char command;
    printf("Welcome to the Post-Apocalyptic RC Vehicle Sim!\n");
    while(1) {
        print_grid(grid);
        printf("Enter a command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);

        if(command == 'q') {
            printf("Exiting simulation. Total items collected: %d\n", vehicle.collectedItems);
            break;
        }

        if(move_vehicle(&vehicle, grid, command) == 0) {
            printf("Try again!\n");
        }
    }

    return 0;
}