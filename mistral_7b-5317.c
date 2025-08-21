//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75

typedef struct {
    int number;
    int is_called;
} BingoNumber;

void generate_bingo_numbers(BingoNumber numbers[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        numbers[i].number = i + 1;
        numbers[i].is_called = 0;
    }
}

void print_bingo_numbers(BingoNumber numbers[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (numbers[i].is_called) {
            printf("[%d] %d (Called)\n", i + 1, numbers[i].number);
        } else {
            printf("[%d] %d (Uncalled)\n", i + 1, numbers[i].number);
        }
    }
}

void call_bingo_number(BingoNumber numbers[], int *called_number, int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (!numbers[i].is_called) {
            numbers[i].is_called = 1;
            *called_number = i;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    BingoNumber bingo_numbers[NUMBERS_COUNT];
    generate_bingo_numbers(bingo_numbers, NUMBERS_COUNT);

    int called_numbers_count = 0;
    int i, j;

    printf("----- BINGO SHOCKED STYLE ----- \n");
    printf("BINGO NUMBERS:\n");

    while (called_numbers_count < NUMBERS_COUNT) {
        int called_number;
        call_bingo_number(bingo_numbers, &called_number, NUMBERS_COUNT);
        printf("\n!!!!! SHOCKED !!!!!\n");
        printf("Number %d called!\n", bingo_numbers[called_number].number);
        printf("----- BINGO CARD ----- \n");
        print_bingo_numbers(bingo_numbers, called_numbers_count + 1);
        printf("------------------------\n");
        called_numbers_count++;
    }

    printf("\n----- BINGO COMPLETE ----- \n");

    return 0;
}