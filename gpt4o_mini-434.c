//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define NUMBER_OF_ENEMIES 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

char grid[GRID_SIZE][GRID_SIZE];
Player holmes;
Enemy criminals[NUMBER_OF_ENEMIES];
int cluesCollected = 0;

void initializeGame() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    holmes.x = 0;
    holmes.y = 0;
    grid[holmes.x][holmes.y] = 'H';

    for (int i = 0; i < NUMBER_OF_ENEMIES; i++) {
        criminals[i].x = rand() % GRID_SIZE;
        criminals[i].y = rand() % GRID_SIZE;
        while (grid[criminals[i].x][criminals[i].y] != '.') {
            criminals[i].x = rand() % GRID_SIZE;
            criminals[i].y = rand() % GRID_SIZE;
        }
        grid[criminals[i].x][criminals[i].y] = 'C';
    }
}

void printGrid() {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(grid[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
    printf("Clues collected: %d\n", cluesCollected);
}

bool isGameOver() {
    for (int i = 0; i < NUMBER_OF_ENEMIES; i++) {
        if (holmes.x == criminals[i].x && holmes.y == criminals[i].y) {
            return true;
        }
    }
    return false;
}

bool isVictory() {
    return cluesCollected >= 5;
}

void updatePosition(int newX, int newY) {
    if (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE) {
        if (grid[newX][newY] == 'C') {
            return; // Hit a criminal
        }
        if (grid[newX][newY] == '.') {
            grid[holmes.x][holmes.y] = '.';
        }

        holmes.x = newX;
        holmes.y = newY;

        if (grid[newX][newY] == 'C') {
            // Captured!
            return;
        }

        if (rand() % 5 == 0) { // Add clue occasionally
            grid[holmes.x][holmes.y] = 'C'; // Use 'C' for clues temporarily
            cluesCollected++;
        }

        grid[holmes.x][holmes.y] = 'H';
    }
}

void moveEnemies() {
    for (int i = 0; i < NUMBER_OF_ENEMIES; i++) {
        int direction = rand() % 4;
        int oldX = criminals[i].x;
        int oldY = criminals[i].y;

        switch (direction) {
            case 0: criminals[i].x = (criminals[i].x + 1) % GRID_SIZE; break; // Move down
            case 1: criminals[i].y = (criminals[i].y + 1) % GRID_SIZE; break; // Move right
            case 2: criminals[i].x = (criminals[i].x - 1 + GRID_SIZE) % GRID_SIZE; break; // Move up
            case 3: criminals[i].y = (criminals[i].y - 1 + GRID_SIZE) % GRID_SIZE; break; // Move left
        }

        // Check if the enemy has moved to a valid position
        if (grid[criminals[i].x][criminals[i].y] != 'H') {
            grid[oldX][oldY] = '.';
            grid[criminals[i].x][criminals[i].y] = 'C';
        } else {
            criminals[i].x = oldX;
            criminals[i].y = oldY;
        }
    }
}

void gameLoop() {
    char command;
    while (true) {
        printGrid();
        if (isGameOver()) {
            printf("Sherlock Holmes was captured by the criminals!\n");
            break;
        }
        if (isVictory()) {
            printf("Sherlock Holmes has collected enough clues! Victory!\n");
            break;
        }

        printf("Enter command (w/a/s/d to move): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': updatePosition(holmes.x - 1, holmes.y); break; // Up
            case 'a': updatePosition(holmes.x, holmes.y - 1); break; // Left
            case 's': updatePosition(holmes.x + 1, holmes.y); break; // Down
            case 'd': updatePosition(holmes.x, holmes.y + 1); break; // Right
            default: printf("Invalid command!\n"); break;
        }

        moveEnemies();
        usleep(500000); // Control speed of the game
    }
}

int main() {
    srand(time(NULL));
    initializeGame();
    gameLoop();
    return 0;
}