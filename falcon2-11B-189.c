//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 100
#define BOARD_SIZE_SQ (BOARD_SIZE * BOARD_SIZE)

typedef struct {
    int x;
    int y;
} node_t;

typedef struct {
    int occupied;
    int neighbors;
} board_t;

int is_valid(int x, int y) {
    return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

void initialize_board(board_t* board) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE_SQ; i++) {
        board[i].occupied = rand() % 2 == 0? 1 : 0;
        board[i].neighbors = 0;
    }
}

void check_neighbors(node_t* node, board_t* board) {
    int x = node->x, y = node->y;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (is_valid(x + dx, y + dy)) {
                int index = y * BOARD_SIZE + x + dx + dy * BOARD_SIZE;
                board[index].neighbors++;
            }
        }
    }
}

int main() {
    board_t board[BOARD_SIZE_SQ];
    initialize_board(board);

    int i, j, k;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            node_t node = {.x = i,.y = j};
            check_neighbors(&node, board);
        }
    }

    printf("Board: \n");
    for (i = 0; i < BOARD_SIZE_SQ; i++) {
        if (board[i].occupied) {
            printf("1 ");
        } else {
            printf("0 ");
        }
        if ((i + 1) % BOARD_SIZE == 0) {
            printf("\n");
        }
    }

    return 0;
}