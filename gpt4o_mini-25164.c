//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD ' '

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
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Press 'q' to quit, or any other key to continue...\n");
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;

            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (x == 0 && y == 0) continue; // Skip the cell itself
                    int ni = i + x, nj = j + y;
                    if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                        alive_neighbors += (grid[ni][nj] == ALIVE);
                    }
                }
            }

            if (grid[i][j] == ALIVE) {
                new_grid[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
            } else {
                new_grid[i][j] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid));
}

void set_initial_state(char grid[HEIGHT][WIDTH]) {
    int x, y;
    printf("Enter the coordinates of live cells (x y) or '-1 -1' to finish:\n");
    while (1) {
        scanf("%d %d", &x, &y);
        if (x == -1 && y == -1) break;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            grid[y][x] = ALIVE;
        } else {
            printf("Invalid coordinates. Try again.\n");
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    initialize_grid(grid);
    set_initial_state(grid);

    char input;
    do {
        print_grid(grid);
        update_grid(grid);
        input = getchar();
        // Clear the input buffer
        while (getchar() != '\n');
        usleep(300000); // Sleep for 300ms
    } while (input != 'q');

    printf("Exiting Game of Life...\n");
    return 0;
}