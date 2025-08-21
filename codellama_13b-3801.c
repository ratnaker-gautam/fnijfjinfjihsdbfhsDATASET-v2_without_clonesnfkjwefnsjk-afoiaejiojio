//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BINGO_NUMBERS 90
#define MAX_BINGO_NUMBER 99
#define MAX_BINGO_BOARD 5

typedef struct {
    int numbers[NUM_BINGO_NUMBERS];
    int board[MAX_BINGO_BOARD][MAX_BINGO_BOARD];
} BingoBoard;

void init_numbers(int numbers[NUM_BINGO_NUMBERS]) {
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        numbers[i] = i + 1;
    }
}

void init_board(BingoBoard *board) {
    for (int i = 0; i < MAX_BINGO_BOARD; i++) {
        for (int j = 0; j < MAX_BINGO_BOARD; j++) {
            board->board[i][j] = -1;
        }
    }
}

void draw_numbers(int numbers[NUM_BINGO_NUMBERS]) {
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

void draw_board(BingoBoard *board) {
    for (int i = 0; i < MAX_BINGO_BOARD; i++) {
        for (int j = 0; j < MAX_BINGO_BOARD; j++) {
            if (board->board[i][j] != -1) {
                printf("%d ", board->board[i][j]);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int check_win(BingoBoard *board) {
    for (int i = 0; i < MAX_BINGO_BOARD; i++) {
        for (int j = 0; j < MAX_BINGO_BOARD; j++) {
            if (board->board[i][j] == -1) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    int numbers[NUM_BINGO_NUMBERS];
    init_numbers(numbers);

    BingoBoard board;
    init_board(&board);

    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        int num = rand() % MAX_BINGO_NUMBER + 1;
        board.board[num / 10 - 1][num % 10 - 1] = num;
    }

    draw_numbers(numbers);
    draw_board(&board);

    while (1) {
        int num = rand() % MAX_BINGO_NUMBER + 1;
        if (board.board[num / 10 - 1][num % 10 - 1] != -1) {
            continue;
        }
        board.board[num / 10 - 1][num % 10 - 1] = num;
        draw_board(&board);
        if (check_win(&board)) {
            printf("Bingo!\n");
            break;
        }
    }

    return 0;
}