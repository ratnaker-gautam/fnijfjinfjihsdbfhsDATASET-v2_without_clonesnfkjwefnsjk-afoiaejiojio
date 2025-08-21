//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PUZZLE_DIMENSION 10

typedef struct {
    char letter;
    int x, y;
} PuzzleCell;

PuzzleCell grid[PUZZLE_DIMENSION][PUZZLE_DIMENSION];
int numMoves = 0;

void printGrid() {
    for (int i = 0; i < PUZZLE_DIMENSION; i++) {
        for (int j = 0; j < PUZZLE_DIMENSION; j++) {
            printf("%c%d, %d", grid[i][j].letter, grid[i][j].x, grid[i][j].y);
            if (i == PUZZLE_DIMENSION - 1 && j == PUZZLE_DIMENSION - 1) {
                printf(" (%d moves)\n", numMoves);
            } else {
                printf(" ");
            }
        }
    }
}

void movePuzzle(char direction) {
    if (direction == 'U') {
        for (int i = 0; i < PUZZLE_DIMENSION; i++) {
            for (int j = 0; j < PUZZLE_DIMENSION; j++) {
                if (grid[i][j].letter == ' ') {
                    grid[i][j].x++;
                    break;
                }
            }
        }
    } else if (direction == 'D') {
        for (int i = 0; i < PUZZLE_DIMENSION; i++) {
            for (int j = 0; j < PUZZLE_DIMENSION; j++) {
                if (grid[i][j].letter == ' ') {
                    grid[i][j].x--;
                    break;
                }
            }
        }
    } else if (direction == 'L') {
        for (int i = 0; i < PUZZLE_DIMENSION; i++) {
            for (int j = 0; j < PUZZLE_DIMENSION; j++) {
                if (grid[i][j].letter == ' ') {
                    grid[i][j].y++;
                    break;
                }
            }
        }
    } else if (direction == 'R') {
        for (int i = 0; i < PUZZLE_DIMENSION; i++) {
            for (int j = 0; j < PUZZLE_DIMENSION; j++) {
                if (grid[i][j].letter == ' ') {
                    grid[i][j].y--;
                    break;
                }
            }
        }
    }
    numMoves++;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < PUZZLE_DIMENSION; i++) {
        for (int j = 0; j < PUZZLE_DIMENSION; j++) {
            grid[i][j].letter = ' ';
            grid[i][j].x = i * 3 + j % 3;
            grid[i][j].y = j / 3;
        }
    }
    char direction;
    do {
        printf("Enter a direction (U, D, L, R): ");
        scanf(" %c", &direction);
        movePuzzle(direction);
    } while (direction != 'Q');
    printGrid();
    return 0;
}