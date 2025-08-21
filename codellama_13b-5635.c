//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_BOARD_SIZE 5
#define BINGO_BOARD_SIZE_SQUARED 25

typedef struct {
    int row;
    int col;
    int value;
} BingoSquare;

typedef struct {
    BingoSquare squares[BINGO_BOARD_SIZE_SQUARED];
    int num_squares;
} BingoBoard;

typedef struct {
    BingoBoard board;
    int num_called;
    int called_numbers[BINGO_BOARD_SIZE_SQUARED];
} BingoGame;

void init_bingo_board(BingoBoard* board) {
    int i, j;
    for (i = 0; i < BINGO_BOARD_SIZE; i++) {
        for (j = 0; j < BINGO_BOARD_SIZE; j++) {
            board->squares[i * BINGO_BOARD_SIZE + j].row = i;
            board->squares[i * BINGO_BOARD_SIZE + j].col = j;
            board->squares[i * BINGO_BOARD_SIZE + j].value = 1 + rand() % 90 + 10;
        }
    }
    board->num_squares = BINGO_BOARD_SIZE_SQUARED;
}

void init_bingo_game(BingoGame* game) {
    int i;
    for (i = 0; i < BINGO_BOARD_SIZE_SQUARED; i++) {
        game->called_numbers[i] = 0;
    }
    game->num_called = 0;
    init_bingo_board(&game->board);
}

void call_number(BingoGame* game, int number) {
    int i;
    for (i = 0; i < game->board.num_squares; i++) {
        if (game->board.squares[i].value == number) {
            game->called_numbers[i] = 1;
            game->num_called++;
            break;
        }
    }
}

int check_for_bingo(BingoGame* game) {
    int i, j, row_sum, col_sum;
    for (i = 0; i < BINGO_BOARD_SIZE; i++) {
        row_sum = 0;
        col_sum = 0;
        for (j = 0; j < BINGO_BOARD_SIZE; j++) {
            row_sum += game->called_numbers[i * BINGO_BOARD_SIZE + j];
            col_sum += game->called_numbers[j * BINGO_BOARD_SIZE + i];
        }
        if (row_sum == BINGO_BOARD_SIZE || col_sum == BINGO_BOARD_SIZE) {
            return 1;
        }
    }
    return 0;
}

int main() {
    BingoGame game;
    int i, number;

    srand(time(NULL));

    init_bingo_game(&game);

    for (i = 0; i < BINGO_BOARD_SIZE_SQUARED; i++) {
        number = 1 + rand() % 90 + 10;
        call_number(&game, number);
        printf("Number called: %d\n", number);
        if (check_for_bingo(&game)) {
            printf("Bingo! You win!\n");
            break;
        }
    }

    return 0;
}