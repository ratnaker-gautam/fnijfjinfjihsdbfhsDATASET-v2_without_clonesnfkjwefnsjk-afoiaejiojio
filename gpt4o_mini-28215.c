//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(char grid[HEIGHT][WIDTH]);
void display(char grid[HEIGHT][WIDTH]);
void update(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);
void clearScreen();
void delay(int seconds);

int main() {
    char grid[HEIGHT][WIDTH];
    char newGrid[HEIGHT][WIDTH];
    bool running = true;
    char command;

    initialize(grid);

    while (running) {
        clearScreen();
        display(grid);
        printf("\nCommands: 'n' for next generation, 'r' to reset, 'q' to quit\n");
        printf("Enter command: ");
        command = getchar();
        getchar(); // to consume the newline character

        switch (command) {
            case 'n':
                update(grid, newGrid);
                memcpy(grid, newGrid, sizeof(grid));
                delay(1);
                break;
            case 'r':
                initialize(grid);
                break;
            case 'q':
                running = false;
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    memset(grid, ' ', sizeof(char) * HEIGHT * WIDTH); // fill grid with spaces
    // Adding some initial live cells
    grid[9][8] = grid[9][9] = grid[9][10] = 'O'; // Horizontal line
    grid[8][9] = 'O'; // Glider element
    grid[10][9] = 'O';
}

void display(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
}

void update(char grid[HEIGHT][WIDTH], char newGrid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);

            if (grid[y][x] == 'O') {
                // Cell is alive
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 'O' : ' ';
            } else {
                // Cell is dead
                newGrid[y][x] = (aliveNeighbors == 3) ? 'O' : ' ';
            }
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // skip the current cell

            int newX = x + j;
            int newY = y + i;

            // Wrap around edges
            newX = (newX + WIDTH) % WIDTH;
            newY = (newY + HEIGHT) % HEIGHT;

            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                if (grid[newY][newX] == 'O') {
                    count++;
                }
            }
        }
    }
    return count;
}

void clearScreen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}

void delay(int seconds) {
    sleep(seconds);
}