//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

void initialize(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);
void clearScreen();

int main() {
    srand(time(NULL));  // Seed for the random number generator
    char grid[HEIGHT][WIDTH];
    char newGrid[HEIGHT][WIDTH];
    char command;

    initialize(grid);

    while (1) {
        clearScreen();
        printGrid(grid);
        updateGrid(grid, newGrid);
        printf("Press 'n' for next generation, 'q' to quit: ");
        command = getchar();
        getchar(); // To consume the newline character after pressing Enter

        if (command == 'q') {
            break;
        }
        usleep(500000); // Pause for half a second
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? ALIVE : DEAD;  // Randomly fill the grid
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

void updateGrid(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == ALIVE) {
                // Any live cell with two or three live neighbours survives
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? ALIVE : DEAD;
            } else {
                // Any dead cell with exactly three live neighbours becomes a live cell
                newGrid[y][x] = (aliveNeighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (grid[ny][nx] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void clearScreen() {
    // ANSI escape code to clear the terminal screen
    printf("\033[H\033[J");
}