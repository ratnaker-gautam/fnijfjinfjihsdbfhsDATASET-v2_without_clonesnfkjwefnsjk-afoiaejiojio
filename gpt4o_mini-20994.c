//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_MINES 5
#define EMPTY ' '
#define MINE 'M'
#define REVEALED '*'
#define HIDDEN '#'

typedef struct {
    char grid[GRID_SIZE][GRID_SIZE];
    char revealed[GRID_SIZE][GRID_SIZE];
    int mines[GRID_SIZE][GRID_SIZE];
    int gameOver;
    int minesPlaced;
} Minefield;

void initializeMinefield(Minefield *field) {
    field->gameOver = 0;
    field->minesPlaced = 0;

    // Initialize grids
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            field->grid[i][j] = EMPTY;
            field->revealed[i][j] = HIDDEN;
            field->mines[i][j] = 0;
        }
    }

    // Place mines randomly
    while (field->minesPlaced < NUM_MINES) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;

        if (field->grid[x][y] != MINE) {
            field->grid[x][y] = MINE;
            field->minesPlaced++;
        }
    }

    // Calculate adjacent mines for each cell
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (field->grid[i][j] != MINE) {
                for (int x = -1; x <= 1; x++) {
                    for (int y = -1; y <= 1; y++) {
                        if (x == 0 && y == 0) continue;
                        int ni = i + x;
                        int nj = j + y;

                        if (ni >= 0 && ni < GRID_SIZE && nj >= 0 && nj < GRID_SIZE) {
                            if (field->grid[ni][nj] == MINE) {
                                field->mines[i][j]++;
                            }
                        }
                    }
                }
            }
        }
    }
}

void printMinefield(Minefield *field) {
    printf("   ");
    for (int i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    
    for (int i = 0; i < GRID_SIZE; i++) {
        printf("%d  ", i);
        for (int j = 0; j < GRID_SIZE; j++) {
            if (field->revealed[i][j] == REVEALED) {
                if (field->grid[i][j] == MINE)
                    printf("%c ", MINE);
                else
                    printf("%d ", field->mines[i][j]);
            } else {
                printf("%c ", field->revealed[i][j]);
            }
        }
        printf("\n");
    }
}

void revealCell(Minefield *field, int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE || field->revealed[x][y] == REVEALED) {
        return;
    }

    field->revealed[x][y] = REVEALED;

    if (field->grid[x][y] == MINE) {
        field->gameOver = 1;
        return;
    }

    if (field->mines[x][y] == 0) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) continue;
                revealCell(field, x + i, y + j);
            }
        }
    }
}

int main() {
    srand(time(0));
    Minefield field;
    initializeMinefield(&field);

    while (!field.gameOver) {
        printMinefield(&field);
        int x, y;

        printf("Enter row and column to reveal (e.g., 2 3): ");
        scanf("%d %d", &x, &y);

        if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
            printf("Invalid coordinates! Try again.\n");
            continue;
        }

        revealCell(&field, x, y);
    }

    // Final game over reveal
    printf("Game Over! Here was the minefield:\n");
    printMinefield(&field);
    
    return 0;
}