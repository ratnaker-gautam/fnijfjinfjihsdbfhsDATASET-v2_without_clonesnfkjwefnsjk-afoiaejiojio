//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define ROWS 20
#define COLS 40
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initialize_grid(char grid[ROWS][COLS]);
void display_grid(char grid[ROWS][COLS]);
void update_grid(char grid[ROWS][COLS]);
int count_neighbors(char grid[ROWS][COLS], int x, int y);
void copy_grid(char source[ROWS][COLS], char dest[ROWS][COLS]);
void clear_screen();

int main() {
    char grid[ROWS][COLS];
    char temp_grid[ROWS][COLS];
    char command;
    
    initialize_grid(grid);
    
    printf("Welcome to Conway's Game of Life!\n");
    printf("Use 'c' to toggle a cell (row and column) and 'q' to quit.\n");
    printf("Press Enter to start the simulation...\n");
    getchar(); // Wait for user input to start
    
    while (1) {
        clear_screen();
        display_grid(grid);

        printf("Next generation in 1 second...\n");
        sleep(1); // Delay for one second
        
        update_grid(grid);
    }
    
    return 0;
}

void initialize_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = DEAD; // Initialize all cells as DEAD
        }
    }

    // Initial Pattern: Glider
    grid[1][2] = grid[2][3] = grid[3][1] = grid[3][2] = grid[3][3] = ALIVE;
}

void display_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void update_grid(char grid[ROWS][COLS]) {
    char new_grid[ROWS][COLS];
    copy_grid(grid, new_grid);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[i][j] = DEAD; // Cell dies
                }
            } else {
                if (neighbors == 3) {
                    new_grid[i][j] = ALIVE; // Cell becomes alive
                }
            }
        }
    }
    copy_grid(new_grid, grid);
}

int count_neighbors(char grid[ROWS][COLS], int x, int y) {
    int directions[8][2] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1},           {0, 1},
        {1, -1}, {1, 0}, {1, 1}
    };
    int count = 0;

    for (int i = 0; i < 8; i++) {
        int new_x = x + directions[i][0];
        int new_y = y + directions[i][1];
        
        if (new_x >= 0 && new_x < ROWS && new_y >= 0 && new_y < COLS) {
            if (grid[new_x][new_y] == ALIVE)
                count++;
        }
    }
    return count;
}

void copy_grid(char source[ROWS][COLS], char dest[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        memcpy(dest[i], source[i], COLS);
    }
}

void clear_screen() {
    // ANSI escape code to clear the terminal screen
    printf("\033[H\033[J");
}