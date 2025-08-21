//GEMINI-pro DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10
#define NUM_NEIGHBORS 8

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int num_mines;
    Point neighbors[NUM_NEIGHBORS];
} Cell;

Cell board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].num_mines = 0;
            for (int k = 0; k < NUM_NEIGHBORS; k++) {
                board[i][j].neighbors[k].x = -1;
                board[i][j].neighbors[k].y = -1;
            }
        }
    }
}

void place_mines() {
    srand(time(NULL));
    for (int i = 0; i < NUM_MINES; i++) {
        int x = rand() % BOARD_SIZE;
        int y = rand() % BOARD_SIZE;
        if (board[x][y].num_mines == 0) {
            board[x][y].num_mines = -1;
            for (int j = 0; j < NUM_NEIGHBORS; j++) {
                int dx = x + (j % 3 - 1);
                int dy = y + (j / 3 - 1);
                if (dx >= 0 && dx < BOARD_SIZE && dy >= 0 && dy < BOARD_SIZE) {
                    board[dx][dy].num_mines++;
                }
            }
        }
    }
}

void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].num_mines == -1) {
                printf(" * ");
            } else {
                printf(" %d ", board[i][j].num_mines);
            }
        }
        printf("\n");
    }
}

int main() {
    init_board();
    place_mines();
    print_board();
    return 0;
}