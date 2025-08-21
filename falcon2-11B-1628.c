//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 50

typedef struct {
    int live_neighbors[8];
    int status;
} Cell;

Cell board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].status = rand() % 2;
            board[i][j].live_neighbors[0] = 0;
            board[i][j].live_neighbors[1] = 0;
            board[i][j].live_neighbors[2] = 0;
            board[i][j].live_neighbors[3] = 0;
            board[i][j].live_neighbors[4] = 0;
            board[i][j].live_neighbors[5] = 0;
            board[i][j].live_neighbors[6] = 0;
            board[i][j].live_neighbors[7] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j].status);
        }
        printf("\n");
    }
}

void update_neighbors(int i, int j) {
    board[i][j].live_neighbors[0] = 0;
    board[i][j].live_neighbors[1] = 0;
    board[i][j].live_neighbors[2] = 0;
    board[i][j].live_neighbors[3] = 0;
    board[i][j].live_neighbors[4] = 0;
    board[i][j].live_neighbors[5] = 0;
    board[i][j].live_neighbors[6] = 0;
    board[i][j].live_neighbors[7] = 0;

    if (i > 0 && j > 0 && j < BOARD_SIZE - 1 && i < BOARD_SIZE - 1) {
        board[i][j].live_neighbors[0] = board[i - 1][j - 1].status;
        board[i][j].live_neighbors[1] = board[i - 1][j].status;
        board[i][j].live_neighbors[2] = board[i - 1][j + 1].status;
        board[i][j].live_neighbors[3] = board[i][j + 1].status;
        board[i][j].live_neighbors[4] = board[i + 1][j + 1].status;
        board[i][j].live_neighbors[5] = board[i + 1][j].status;
        board[i][j].live_neighbors[6] = board[i + 1][j - 1].status;
        board[i][j].live_neighbors[7] = board[i][j - 1].status;
    }
}

void update_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].status == 1 && board[i][j].live_neighbors[0] == 2 && board[i][j].live_neighbors[1] == 2 && board[i][j].live_neighbors[2] == 2 && board[i][j].live_neighbors[3] == 2 && board[i][j].live_neighbors[4] == 2 && board[i][j].live_neighbors[5] == 2 && board[i][j].live_neighbors[6] == 2 && board[i][j].live_neighbors[7] == 2) {
                board[i][j].status = 1;
            } else if (board[i][j].status == 0 && board[i][j].live_neighbors[0] == 3 && board[i][j].live_neighbors[1] == 3 && board[i][j].live_neighbors[2] == 3 && board[i][j].live_neighbors[3] == 3 && board[i][j].live_neighbors[4] == 3 && board[i][j].live_neighbors[5] == 3 && board[i][j].live_neighbors[6] == 3 && board[i][j].live_neighbors[7] == 3) {
                board[i][j].status = 1;
            }
        }
    }
}

int main() {
    init_board();
    print_board();
    for (int i = 0; i < 50; i++) {
        update_board();
        print_board();
        sleep(1);
    }
    return 0;
}