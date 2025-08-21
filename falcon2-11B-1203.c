//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_bingo(int board[5][5], int winning_numbers[][2], int bingo_count, int* board_is_full);

int main(void) {
    srand(time(0));
    int board[5][5] = {
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 }
    };
    int winning_numbers[10][2] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10},
        {11, 12},
        {13, 14},
        {15, 16},
        {17, 18},
        {19, 20}
    };
    int bingo_count = 0;
    int board_is_full = 0;
    int num_called;
    int* numbers_to_call;

    printf("Welcome to the Paranoid Bingo Simulator!\n\n");
    printf("This program will generate a bingo board and call numbers randomly.\n");
    printf("You will need to mark off the numbers as they are called.\n");
    printf("When you have a full row, column, or diagonal, you will have a 'bingo'!\n");
    printf("The first person to get 'bingo' wins!\n\n");

    print_bingo(board, winning_numbers, bingo_count, &board_is_full);

    do {
        num_called = rand() % 20;
        numbers_to_call = (int*)malloc(sizeof(int) * num_called);

        for (int i = 0; i < num_called; i++) {
            numbers_to_call[i] = rand() % 20 + 1;
        }

        printf("Numbers called: ");
        for (int i = 0; i < num_called; i++) {
            printf("%d ", numbers_to_call[i]);
        }
        printf("\n");

        for (int i = 0; i < num_called; i++) {
            for (int j = 0; j < 5; j++) {
                if (board[j][numbers_to_call[i] - 1] == 1) {
                    break;
                } else {
                    board[j][numbers_to_call[i] - 1] = 1;
                }
            }
        }

        if (board_is_full) {
            break;
        }
    } while (bingo_count < 1);

    if (board_is_full) {
        printf("Congratulations, you have won!\n\n");
    } else {
        printf("Sorry, no one has won yet...\n\n");
    }

    free(numbers_to_call);

    return 0;
}

void print_bingo(int board[5][5], int winning_numbers[][2], int bingo_count, int* board_is_full) {
    printf("Board:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == 1) {
                printf("  x ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }

    printf("Winning numbers: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", winning_numbers[i][0]);
        if ((i + 1) % 2 == 0) {
            printf(" - ");
        }
    }
    printf("\n");

    printf("Bingo count: %d\n", bingo_count);

    if (*board_is_full) {
        printf("Board is full!\n");
    }
}