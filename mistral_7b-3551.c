//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75
#define MAX_PLAYERS 10

typedef struct {
    int number;
    int is_called;
} bingo_number;

typedef struct {
    int id;
    bingo_number numbers[BOARD_SIZE][BOARD_SIZE];
} player;

void generate_numbers(bingo_number numbers[]) {
    int i;
    for (i = 0; i < NUMBERS_COUNT; i++) {
        numbers[i].number = i + 1;
        numbers[i].is_called = 0;
    }
}

void print_board(bingo_number board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j].number);
        }
        printf("\n");
    }
}

int check_bingo(bingo_number board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j, row_bingo, column_bingo, diagonal_bingo;

    for (i = 0; i < BOARD_SIZE; i++) {
        row_bingo = 1;
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!board[i][j].is_called) {
                row_bingo = 0;
                break;
            }
        }
        if (row_bingo) {
            printf("Player %d has won in row %d\n", 1, i + 1);
            return 1;
        }
    }

    for (i = 0; i < BOARD_SIZE; i++) {
        column_bingo = 1;
        for (j = 0; j < BOARD_SIZE; j++) {
            if (!board[j][i].is_called) {
                column_bingo = 0;
                break;
            }
        }
        if (column_bingo) {
            printf("Player %d has won in column %d\n", 1, i + 1);
            return 1;
        }
    }

    diagonal_bingo = 1;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (!board[i][i].is_called) {
            diagonal_bingo = 0;
            break;
        }
    }

    diagonal_bingo = 1;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (!board[i][BOARD_SIZE - i - 1].is_called) {
            diagonal_bingo = 0;
            break;
        }
    }

    if (diagonal_bingo) {
        printf("Player %d has won diagonally\n", 1);
        return 1;
    }

    return 0;
}

void simulate_bingo(player *players, int players_count) {
    int i, j, number, winner_id = -1;
    bingo_number called_numbers[NUMBERS_COUNT];

    srand(time(NULL));

    generate_numbers(called_numbers);

    for (i = 0; i < NUMBERS_COUNT && players_count > 0; i++) {
        number = called_numbers[i].number;

        for (j = 0; j < MAX_PLAYERS; j++) {
            if (players[j].id == -1 || players[j].id > players_count) {
                continue;
            }

            if (!players[j].numbers[number / 10 - 1][number % 10 - 1].is_called) {
                players[j].numbers[number / 10 - 1][number % 10 - 1].is_called = 1;
                printf("Player %d has been called number %d\n", players[j].id, number);
                if (check_bingo(players[j].numbers)) {
                    winner_id = players[j].id;
                    break;
                }
            }
        }

        if (winner_id != -1) {
            break;
        }
    }

    if (winner_id != -1) {
        printf("Player %d has won the game\n", winner_id);
    }
}

int main() {
    int players_count = 3;
    player players[MAX_PLAYERS];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i + 1;
        players[i].id = -1;
    }

    simulate_bingo(players, players_count);

    return 0;
}