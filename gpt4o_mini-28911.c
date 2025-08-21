//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void drawBorder() {
    for (int i = 0; i < WIDTH + 2; ++i) {
        printf("#");
    }
    printf("\n");
}

void drawArtisticGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        printf("#");
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j]);
        }
        printf("#\n");
    }
}

void fillGridWithSpaces(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = ' ';
        }
    }
}

void addRandomSymbols(char grid[HEIGHT][WIDTH], int numSymbols) {
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < numSymbols; ++i) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        char symbol = '*';

        // Add a random symbol at position (x, y)
        if (grid[x][y] == ' ') {
            grid[x][y] = symbol;
        }
    }
}

int countSymbol(char grid[HEIGHT][WIDTH], char symbol) {
    int count = 0;
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == symbol) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    char grid[HEIGHT][WIDTH];
    fillGridWithSpaces(grid);

    int numSymbols = 15; // Change as needed
    addRandomSymbols(grid, numSymbols);

    while (1) {
        clearScreen();
        drawBorder();
        drawArtisticGrid(grid);
        drawBorder();

        int symbolCount = countSymbol(grid, '*');
        printf("Current Symbol Count: %d\n", symbolCount);
        printf("Press Ctrl+C to exit...\n");

        sleep(2); // Refresh every 2 seconds
    }

    return 0;
}