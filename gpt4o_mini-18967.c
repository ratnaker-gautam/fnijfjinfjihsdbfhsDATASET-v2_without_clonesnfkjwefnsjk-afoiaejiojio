//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_MINES 5

typedef struct {
    int revealed;
    int isMine;
    int neighborMines;
} Cell;

Cell grid[GRID_SIZE][GRID_SIZE];

void initializeGrid() {
    // Reset grid and place mines.
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].revealed = 0;
            grid[i][j].isMine = 0;
            grid[i][j].neighborMines = 0;
        }
    }

    srand(time(NULL));
    for (int m = 0; m < NUM_MINES; ) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (!grid[x][y].isMine) {
            grid[x][y].isMine = 1;
            m++;
            // Update neighbor counts.
            for (int nx = x - 1; nx <= x + 1; nx++) {
                for (int ny = y - 1; ny <= y + 1; ny++) {
                    if (nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE) {
                        grid[nx][ny].neighborMines++;
                    }
                }
            }
        }
    }
}

void printGrid() {
    printf("  ");
    for (int j = 0; j < GRID_SIZE; j++) {
        printf("%d ", j);
    }
    printf("\n");
    
    for (int i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].revealed) {
                if (grid[i][j].isMine) {
                    printf("* ");
                } else {
                    printf("%d ", grid[i][j].neighborMines);
                }
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

int revealCell(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE || grid[x][y].revealed) {
        return 0; // Invalid move.
    }
    grid[x][y].revealed = 1;
    if (grid[x][y].isMine) {
        return -1; // Hit a mine.
    }
    return 1; // Cell revealed successfully.
}

int main() {
    initializeGrid();

    while (1) {
        printGrid();
        printf("Enter coordinates to reveal (row column): ");
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) {
            printf("Invalid input. Please enter two numbers.\n");
            while(getchar() != '\n'); // Clear the input buffer.
            continue;
        }

        int result = revealCell(x, y);
        if (result == -1) {
            printf("Boom! You hit a mine. Game Over!\n");
            break;
        } else if (result == 0) {
            printf("Cell already revealed or out of bounds. Try again.\n");
        }

        int won = 1;
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (!grid[i][j].isMine && !grid[i][j].revealed) {
                    won = 0;
                }
            }
        }
        if (won) {
            printf("Congratulations! You've cleared the minefield!\n");
            break;
        }
    }

    return 0;
}