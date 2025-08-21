//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5

typedef struct Cell {
    int x, y;
    char state;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE] = {{
    {0, 0, ' '},
    {1, 0, ' '},
    {2, 0, ' '},
    {3, 0, ' '},
    {4, 0, ' '},
    {0, 1, ' '},
    {1, 1, ' '},
    {2, 1, ' '},
    {3, 1, ' '},
    {4, 1, ' '},
    {0, 2, ' '},
    {1, 2, ' '},
    {2, 2, ' '},
    {3, 2, ' '},
    {4, 2, ' '},
    {0, 3, ' '},
    {1, 3, ' '},
    {2, 3, ' '},
    {3, 3, ' '},
    {4, 3, ' '},
    {0, 4, ' '},
    {1, 4, ' '},
    {2, 4, ' '},
    {3, 4, ' '},
    {4, 4, ' '},
}};

void drawBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", cells[i][j].state);
        }
        printf("\n");
    }
}

int main() {
    drawBoard();

    return 0;
}