//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

enum {
    EMPTY = 0,
    WHITE = 1,
    BLACK = 2
};

void initialize_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int get_empty_spot(char board[BOARD_SIZE][BOARD_SIZE]) {
    int spot_row, spot_col;
    srand(time(NULL));
    spot_row = rand() % BOARD_SIZE;
    spot_col = rand() % BOARD_SIZE;

    while (board[spot_row][spot_col]!= EMPTY) {
        spot_row = rand() % BOARD_SIZE;
        spot_col = rand() % BOARD_SIZE;
    }

    return spot_row * BOARD_SIZE + spot_col;
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int current_player = WHITE;
    int move_count = 0;

    initialize_board(board);
    print_board(board);

    while (move_count < BOARD_SIZE * BOARD_SIZE) {
        int spot = get_empty_spot(board);
        board[spot / BOARD_SIZE][spot % BOARD_SIZE] = current_player;
        move_count++;
        print_board(board);

        if (move_count % 2 == 0) {
            current_player =!current_player;
        }
    }

    return 0;
}