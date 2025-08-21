//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALIVE  'X'
#define DEAD   ' '

#define BOARD_SIZE 20

char board[BOARD_SIZE][BOARD_SIZE];
int board_size;

void init_board(void) {
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            board[i][j] = rand() % 2 ? ALIVE : DEAD;
        }
    }
}

void print_board(void) {
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < board_size && j >= 0 && j < board_size && board[i][j] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_board(void) {
    char new_board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            int count = count_neighbors(i, j);
            if (board[i][j] == ALIVE) {
                new_board[i][j] = count == 2 || count == 3 ? ALIVE : DEAD;
            } else {
                new_board[i][j] = count == 3 ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main(void) {
    board_size = BOARD_SIZE;
    init_board();
    print_board();
    for (int i = 0; i < 100; i++) {
        update_board();
        print_board();
    }
    return 0;
}