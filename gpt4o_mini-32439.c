//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_WIDTH 10
#define GRID_HEIGHT 10
#define NUM_CARS 5
#define NUM_PEDESTRIANS 3

typedef struct {
    int x;
    int y;
} Entity;

Entity cars[NUM_CARS];
Entity pedestrians[NUM_PEDESTRIANS];

char grid[GRID_HEIGHT][GRID_WIDTH];

void initialize_grid() {
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            grid[i][j] = '.';
        }
    }
}

void place_entities(Entity entities[], int count, char symbol) {
    for (int i = 0; i < count; i++) {
        int x = rand() % GRID_WIDTH;
        int y = rand() % GRID_HEIGHT;
        grid[y][x] = symbol;
        entities[i] = (Entity){x, y};
    }
}

void display_grid() {
    system("clear"); // Clear the console
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void move_entity(Entity *entity, char symbol) {
    // Randomly move the entity in a direction
    int direction = rand() % 4;
    int old_x = entity->x;
    int old_y = entity->y;

    if (direction == 0 && entity->y > 0) { // Move up
        entity->y--;
    } else if (direction == 1 && entity->y < GRID_HEIGHT - 1) { // Move down
        entity->y++;
    } else if (direction == 2 && entity->x > 0) { // Move left
        entity->x--;
    } else if (direction == 3 && entity->x < GRID_WIDTH - 1) { // Move right
        entity->x++;
    }

    // Check for collisions
    if (grid[entity->y][entity->x] == '.') {
        grid[old_y][old_x] = '.';
        grid[entity->y][entity->x] = symbol;
    } else {
        // If there's a collision, revert movement
        entity->x = old_x;
        entity->y = old_y;
    }
}

void update_simulation() {
    for (int i = 0; i < NUM_CARS; i++) {
        move_entity(&cars[i], 'C');
    }
    for (int i = 0; i < NUM_PEDESTRIANS; i++) {
        move_entity(&pedestrians[i], 'P');
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    place_entities(cars, NUM_CARS, 'C');
    place_entities(pedestrians, NUM_PEDESTRIANS, 'P');

    while (1) {
        display_grid();
        update_simulation();
        usleep(500000); // Sleep for half a second for simulation speed
    }

    return 0;
}