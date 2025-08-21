//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIVE '#'
#define DEAD '.'

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); 
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; 

            int new_x = (x + dx + HEIGHT) % HEIGHT;
            int new_y = (y + dy + WIDTH) % WIDTH;
            if (grid[new_x][new_y] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);

            if (grid[i][j] == ALIVE) {
                new_grid[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                new_grid[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid));
}

void set_initial_state(char grid[HEIGHT][WIDTH]) {
    printf("Set initial state (enter 'x' to stop):\n");
    char input;
    int x, y;
    
    while (1) {
        printf("Enter coordinates (x y) of alive cell: ");
        if (scanf(" %d %d", &x, &y) != 2) {
            break;
        }
        if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
            printf("Invalid coordinates! Please try again.\n");
            continue;
        }
        grid[x][y] = ALIVE;
        print_grid(grid);
    }
    while ((input = getchar()) != '\n' && input != EOF); // clear input buffer
}

int main() {
    char grid[HEIGHT][WIDTH];

    initialize_grid(grid);
    set_initial_state(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Adjust speed of the simulation
    }

    return 0;
}