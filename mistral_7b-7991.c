//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 25

void print_board(int board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (i % 5 == 0) {
            printf("\n");
        }
        printf(" %d", board[i]);
    }
}

int main() {
    srand(time(NULL));

    int bingo_numbers[BOARD_SIZE];
    int bingo_card[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; ++i) {
        bingo_card[i] = i + 1;
    }

    int called_numbers = 0;
    int row, column, diagonal;

    while (called_numbers < BOARD_SIZE) {
        int number = rand() % BOARD_SIZE + 1;
        bingo_numbers[called_numbers] = number;

        for (int i = 0; i < BOARD_SIZE; ++i) {
            if (bingo_numbers[called_numbers] == bingo_card[i]) {
                bingo_card[i] = -1;
                break;
            }
        }

        ++called_numbers;

        if (called_numbers - 4 >= 0 && bingo_card[called_numbers - 4] == -1 &&
            bingo_card[called_numbers - 3] == -1 &&
            bingo_card[called_numbers - 2] == -1 &&
            bingo_card[called_numbers - 1] == -1) {
            printf("Bingo in row %d!\n", (called_numbers - 4) / 5 + 1);
            row = 1;
            break;
        }

        if (column >= 0 && bingo_card[called_numbers - 1] == -1 &&
            bingo_card[called_numbers - 5] == -1) {
            printf("Bingo in column %d!\n", (called_numbers - 1) % 5 + 1);
            column = 1;
            break;
        }

        if (called_numbers >= 4 && bingo_card[called_numbers - 4] == -1 &&
            bingo_card[called_numbers - 5] == -1 &&
            bingo_card[called_numbers - BOARD_SIZE] == -1) {
            printf("Bingo in diagonal %d!\n", (called_numbers - 4) / 5 + 1);
            diagonal = 1;
            break;
        }
    }

    print_board(bingo_card);

    return 0;
}