//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define PADDING 2
#define CELL_SIZE (WIDTH - 2 * PADDING)
#define BOARD_SIZE (HEIGHT * WIDTH)

typedef struct {
    int x, y;
} Point;

typedef struct {
    char alive;
    Point position;
} Cell;

Cell board[BOARD_SIZE];

void init() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].alive = rand() % 2;
        board[i].position.x = i % WIDTH;
        board[i].position.y = i / WIDTH;
    }
}

void draw() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i].alive) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void nextGeneration() {
    Cell newBoard[BOARD_SIZE];
    int aliveNeighbors = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        int x = board[i].position.x;
        int y = board[i].position.y;
        aliveNeighbors = 0;

        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if ((x + j >= 0 && x + j < WIDTH) && (y + k >= 0 && y + k < HEIGHT)) {
                    int index = (y + k) * WIDTH + x + j;
                    if (board[index].alive) {
                        aliveNeighbors++;
                    }
                }
            }
        }

        if (board[i].alive && (aliveNeighbors == 2 || aliveNeighbors == 3)) {
            newBoard[i].alive = 1;
        } else if (!board[i].alive && aliveNeighbors == 3) {
            newBoard[i].alive = 1;
        } else {
            newBoard[i].alive = 0;
        }
        newBoard[i].position = board[i].position;
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = newBoard[i];
    }
}

int main() {
    init();

    while (1) {
        draw();
        nextGeneration();
        usleep(100000);
    }

    return 0;
}