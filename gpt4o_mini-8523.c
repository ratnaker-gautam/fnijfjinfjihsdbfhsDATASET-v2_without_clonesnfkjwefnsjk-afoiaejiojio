//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define TREASURES 4
#define DANGERS 2

typedef struct {
    int x;
    int y;
} Position;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void placeTreasures(char grid[GRID_SIZE][GRID_SIZE]);
void placeDangers(char grid[GRID_SIZE][GRID_SIZE]);
void displayGrid(char grid[GRID_SIZE][GRID_SIZE], Position playerPos);
int isTreasure(char cell);
int isDanger(char cell);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position playerPos = {0, 0};
    int score = 0;
    int steps = 0;
    char move;

    srand(time(0));
    initializeGrid(grid);
    placeTreasures(grid);
    placeDangers(grid);

    while (1) {
        displayGrid(grid, playerPos);
        printf("Score: %d | Steps: %d\n", score, steps);
        printf("Choose your move (W/A/S/D): ");
        scanf(" %c", &move);

        Position newPos = playerPos;
        if (move == 'W' || move == 'w') {
            newPos.x--;
        } else if (move == 'S' || move == 's') {
            newPos.x++;
        } else if (move == 'A' || move == 'a') {
            newPos.y--;
        } else if (move == 'D' || move == 'd') {
            newPos.y++;
        } else {
            printf("Invalid move! Please use W/A/S/D.\n");
            continue;
        }

        if (newPos.x < 0 || newPos.x >= GRID_SIZE || newPos.y < 0 || newPos.y >= GRID_SIZE) {
            printf("You can't move outside the grid!\n");
            continue;
        }

        playerPos = newPos;
        steps++;

        char cell = grid[playerPos.x][playerPos.y];
        if (isTreasure(cell)) {
            score += 10;
            grid[playerPos.x][playerPos.y] = ' ';
            printf("Congratulations! You found a treasure!\n");
        } else if (isDanger(cell)) {
            printf("Oh no! You encountered a danger!\n");
            score -= 5;
        } else {
            printf("Just an empty space, keep exploring!\n");
        }
    }

    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = ' '; // Empty space
        }
    }
}

void placeTreasures(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < TREASURES; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != ' ');
        grid[x][y] = 'T'; // Treasure
    }
}

void placeDangers(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < DANGERS; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != ' ');
        grid[x][y] = 'D'; // Danger
    }
}

void displayGrid(char grid[GRID_SIZE][GRID_SIZE], Position playerPos) {
    system("clear"); // Clear console for better display
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == playerPos.x && j == playerPos.y) {
                printf("[P] "); // Player position
            } else {
                printf("[%c] ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int isTreasure(char cell) {
    return cell == 'T';
}

int isDanger(char cell) {
    return cell == 'D';
}