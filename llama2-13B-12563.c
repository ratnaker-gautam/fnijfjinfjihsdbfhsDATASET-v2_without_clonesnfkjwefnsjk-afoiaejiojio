//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 500
#define CELL_SIZE 10

typedef struct {
    int x;
    int y;
    char state;
} Cell;

typedef struct {
    Cell cells[WIDTH][HEIGHT];
} GameBoard;

void initBoard(GameBoard *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            board->cells[i][j].x = i * CELL_SIZE;
            board->cells[i][j].y = j * CELL_SIZE;
            board->cells[i][j].state = (i + j) % 2 ? 1 : 0;
        }
    }
}

void updateBoard(GameBoard *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int aliveNeighbors = 0;
            int deadNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0 || i + k < 0 || j + l < 0 || i + k >= WIDTH || j + l >= HEIGHT)
                        continue;
                    if (board->cells[i + k][j + l].state == 1)
                        aliveNeighbors++;
                    else
                        deadNeighbors++;
                }
            }
            if (aliveNeighbors < 2 && deadNeighbors > 0) {
                board->cells[i][j].state = 0;
            } else if (aliveNeighbors > 3) {
                board->cells[i][j].state = 1;
            } else {
                board->cells[i][j].state = board->cells[i][j].state;
            }
        }
    }
}

void drawBoard(GameBoard *board) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (board->cells[i][j].state == 1) {
                printf("O ");
            } else {
                printf(" .");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    GameBoard board;
    initBoard(&board);
    for (int i = 0; i < 100; i++) {
        updateBoard(&board);
        drawBoard(&board);
        printf("Generation %d\n", i + 1);
    }
    return 0;
}