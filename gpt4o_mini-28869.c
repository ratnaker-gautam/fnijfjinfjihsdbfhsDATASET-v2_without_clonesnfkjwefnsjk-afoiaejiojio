//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 25
#define MAX_GENERATIONS 100

typedef struct {
    char grid[HEIGHT][WIDTH];
} World;

void initializeWorld(World *world) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Randomly determine if a cell is alive ('#') or dead ('.')
            world->grid[i][j] = (rand() % 3 == 0) ? '#' : '.';
        }
    }
}

void printWorld(const World *world, int generation) {
    printf("Generation: %d\n", generation);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(world->grid[i][j]);
        }
        putchar('\n');
    }
}

int countLiveNeighbors(const World *world, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = (x + i + HEIGHT) % HEIGHT;
            int ny = (y + j + WIDTH) % WIDTH;
            count += (world->grid[nx][ny] == '#') ? 1 : 0;
        }
    }
    return count;
}

void updateWorld(World *current, World *next) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int liveNeighbors = countLiveNeighbors(current, i, j);
            if (current->grid[i][j] == '#') {
                // Survival conditions for living cells
                next->grid[i][j] = (liveNeighbors == 2 || liveNeighbors == 3) ? '#' : '.';
            } else {
                // Birth condition for dead cells
                next->grid[i][j] = (liveNeighbors == 3) ? '#' : '.';
            }
        }
    }
}

int main() {
    World current, next;
    srand(time(NULL));

    initializeWorld(&current);
    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        printWorld(&current, generation);
        updateWorld(&current, &next);

        // Swap current and next
        World temp = current;
        current = next;
        next = temp;

        // Delay for visual effect
        usleep(200000); // Sleep for 0.2 seconds
    }

    printf("Final Generation: The remnants of humanity struggle on...\n");
    return 0;
}