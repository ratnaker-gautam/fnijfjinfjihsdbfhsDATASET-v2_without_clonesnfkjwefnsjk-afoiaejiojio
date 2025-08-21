//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75

typedef struct {
    int numbers[BOARD_SIZE][BOARD_SIZE];
    int current_number;
} BingoBoard;

void print_board(BingoBoard board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board.numbers[i][j]);
        }
        printf("\n");
    }
}

int generate_random_number() {
    return rand() % NUMBERS_COUNT + 1;
}

void mark_number(BingoBoard* board, int number) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->numbers[i][j] == number) {
                board->numbers[i][j] = -number;
                break;
            }
        }
    }
}

int check_bingo(BingoBoard board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (check_line(board.numbers[i], BOARD_SIZE)) {
            return 1;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (check_line(board.numbers[i], 1)) {
            return 1;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (check_diagonal(board.numbers, i, BOARD_SIZE)) {
            return 1;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (check_diagonal(board.numbers, i, 1)) {
            return 1;
        }
    }

    return 0;
}

int check_line(int line[], int line_size) {
    for (int i = 0; i < line_size; i++) {
        if (line[i] > 0) {
            continue;
        }
        return 0;
    }
    return 1;
}

int check_diagonal(int board[][BOARD_SIZE], int diagonal_start, int diagonal_size) {
    for (int i = 0; i < diagonal_size; i++) {
        if (board[diagonal_start + i][i] > 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    BingoBoard player_board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            player_board.numbers[i][j] = rand() % NUMBERS_COUNT + 1;
        }
    }

    print_board(player_board);

    int called_numbers[NUMBERS_COUNT];
    int numbers_left_to_call = NUMBERS_COUNT;

    while (numbers_left_to_call > 0 && !check_bingo(player_board)) {
        int called_number = generate_random_number();
        mark_number(&player_board, called_number);
        called_numbers[numbers_left_to_call - 1] = called_number;

        printf("Called number: %d\n", called_number);

        numbers_left_to_call--;

        print_board(player_board);
    }

    if (!check_bingo(player_board)) {
        printf("The game is over, the last number called was: %d\n", called_numbers[NUMBERS_COUNT - 1]);
    } else {
        printf("Bingo!\n");
    }

    return 0;
}