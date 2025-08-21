//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE '*'
#define DEAD ' '

void initialize_grid(char grid[HEIGHT][WIDTH]);
void print_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);
void copy_grid(char source[HEIGHT][WIDTH], char destination[HEIGHT][WIDTH]);
void clear_screen();
void choose_pattern(char grid[HEIGHT][WIDTH]);
void sleep_for_seconds(int seconds);

int main() {
    char grid[HEIGHT][WIDTH];
    char next[HEIGHT][WIDTH];

    choose_pattern(grid);

    while (1) {
        clear_screen();
        print_grid(grid);
        update_grid(grid, next);
        copy_grid(next, grid);
        sleep_for_seconds(1);
    }

    return 0;
}

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = DEAD;
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == ALIVE) {
                printf("\033[1;32m%c\033[0m", ALIVE); // Green for alive cells
            } else {
                printf(" "); // Space for dead cells
            }
        }
        printf("\n");
    }
}

void update_grid(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(current, i, j);
            if (current[i][j] == ALIVE) {
                next[i][j] = (neighbors < 2 || neighbors > 3) ? DEAD : ALIVE;
            } else {
                next[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y)) {
                count += (grid[i][j] == ALIVE);
            }
        }
    }
    return count;
}

void copy_grid(char source[HEIGHT][WIDTH], char destination[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        memcpy(destination[i], source[i], sizeof(char) * WIDTH);
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void choose_pattern(char grid[HEIGHT][WIDTH]) {
    initialize_grid(grid);
    
    int choice;
    printf("Choose a pattern to start with:\n");
    printf("1. Glider\n");
    printf("2. Pulsar\n");
    printf("3. Block\n");
    printf("4. Beacon\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: // Glider
            grid[1][2] = ALIVE;
            grid[2][3] = ALIVE;
            grid[3][1] = ALIVE;
            grid[3][2] = ALIVE;
            grid[3][3] = ALIVE;
            break;
        case 2: // Pulsar
            for (int i = 8; i <= 11; i++) {
                grid[9][i] = ALIVE;
                grid[11][i] = ALIVE;
            }
            for (int i = 6; i <= 9; i++) {
                grid[i][7] = ALIVE;
                grid[i][10] = ALIVE;
            }
            break;
        case 3: // Block
            grid[9][9] = ALIVE;
            grid[9][10] = ALIVE;
            grid[10][9] = ALIVE;
            grid[10][10] = ALIVE;
            break;
        case 4: // Beacon
            grid[9][9] = ALIVE;
            grid[9][10] = ALIVE;
            grid[10][9] = ALIVE;
            grid[11][11] = ALIVE;
            grid[10][10] = DEAD;
            grid[11][10] = DEAD;
            break;
        default:
            printf("Invalid choice! Defaulting to Glider.\n");
            choose_pattern(grid);
            break;
    }
}

void sleep_for_seconds(int seconds) {
    sleep(seconds);
}