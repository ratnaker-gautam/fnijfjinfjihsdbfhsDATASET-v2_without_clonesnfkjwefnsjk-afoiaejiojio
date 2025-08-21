//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALLS_COUNT 30
#define NUMBERS_COUNT 15

typedef struct {
    int num;
    int is_marked;
} number;

typedef struct {
    number board[BOARD_SIZE][BOARD_SIZE];
    int marked_nums[NUMBERS_COUNT];
} bingo_board;

void generate_bingo_board(bingo_board *board) {
    int i, j, k;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].num = i * BOARD_SIZE + j + 1;
            board->board[i][j].is_marked = 0;
        }
    }
}

void print_bingo_board(bingo_board board) {
    int i, j;
    printf("======= YOUR BINGO BOARD =======\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("\n|");
        for (j = 0; j < BOARD_SIZE; j++) {
            printf(" %2d |", board.board[i][j].num);
        }
        printf("|\n");
    }
}

void mark_number(bingo_board *board, int number) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j].num == number) {
                board->board[i][j].is_marked = 1;
                break;
            }
        }
        if (j < BOARD_SIZE) break;
    }
}

void generate_random_number(int *number) {
    int max = BALLS_COUNT, min = 1;
    srand(time(NULL));
    *number = (rand() % (max - min + 1)) + min;
}

void check_bingo(bingo_board board) {
    int i, j, bingo = 1;
    for (i = 0; i < BOARD_SIZE && bingo; i++) {
        for (j = 0; j < BOARD_SIZE && bingo; j++) {
            if (!board.board[i][j].is_marked) bingo = 0;
        }
        if (bingo) break;
    }

    if (bingo) {
        printf("\nCongratulations! You've won BINGO!\n");
        exit(0);
    }
}

void play_bingo() {
    bingo_board board;
    int i, j, random_number;

    generate_bingo_board(&board);
    print_bingo_board(board);

    for (i = 0; i < NUMBERS_COUNT; i++) {
        generate_random_number(&random_number);
        mark_number(&board, random_number);
        printf("\nBall number %d has been drawn.\n", random_number);
        check_bingo(board);
    }
}

int main() {
    play_bingo();
    return 0;
}