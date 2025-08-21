//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

void initialize(char world[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            world[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void display(char world[HEIGHT][WIDTH]) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", world[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(char world[HEIGHT][WIDTH], int x, int y) {
    int neighbors = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (!(dx == 0 && dy == 0)) { // Ignore the cell itself
                int newX = (x + dx + HEIGHT) % HEIGHT;
                int newY = (y + dy + WIDTH) % WIDTH;
                if (world[newX][newY] == ALIVE) {
                    neighbors++;
                }
            }
        }
    }
    return neighbors;
}

void update_world(char world[HEIGHT][WIDTH]) {
    char new_world[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(world, i, j);
            if (world[i][j] == ALIVE) {
                new_world[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
            } else {
                new_world[i][j] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            world[i][j] = new_world[i][j];
        }
    }
}

void shape_shift(char world[HEIGHT][WIDTH]) {
    // Make the world oscillate
    for (int step = 0; step < 3; step++) {  // 3 shape shifts
        display(world);
        usleep(500000);  // Sleep for half a second
        update_world(world);
        
        // Create a random shape-shift effect
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (rand() % 10 < 3) { // Randomly shift some cells
                    world[i][j] = (world[i][j] == ALIVE) ? DEAD : ALIVE;
                }
            }
        }
    }
}

int main() {
    char world[HEIGHT][WIDTH];
    srand(time(NULL));
    initialize(world);
    
    while (1) {
        display(world);
        update_world(world);
        shape_shift(world);
        usleep(500000); // Delay for half a second before next generation
    }
    
    return 0;
}