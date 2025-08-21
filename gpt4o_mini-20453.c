//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_bingo_card(int bingo_card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER + 1] = {0};
    int column_ranges[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};

    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            int number;
            do {
                number = rand() % (column_ranges[col][1] - column_ranges[col][0] + 1) + column_ranges[col][0];
            } while (numbers[number]);

            numbers[number] = 1; 
            bingo_card[row][col] = number;
        }
    }

    bingo_card[2][2] = 0; // the center space is a free space
}

void print_bingo_card(int bingo_card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (bingo_card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", bingo_card[row][col]);
            }
        }
        printf("\n");
    }
}

void mark_number(int bingo_card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (bingo_card[row][col] == number) {
                bingo_card[row][col] = 0; // mark the number
                return;
            }
        }
    }
}

bool check_bingo(int bingo_card[BINGO_SIZE][BINGO_SIZE]) {
    for (int row = 0; row < BINGO_SIZE; row++) { // check rows
        if (bingo_card[row][0] == 0 && bingo_card[row][1] == 0 && bingo_card[row][2] == 0 &&
            bingo_card[row][3] == 0 && bingo_card[row][4] == 0) {
            return true;
        }
    }

    for (int col = 0; col < BINGO_SIZE; col++) { // check columns
        if (bingo_card[0][col] == 0 && bingo_card[1][col] == 0 && bingo_card[2][col] == 0 &&
            bingo_card[3][col] == 0 && bingo_card[4][col] == 0) {
            return true;
        }
    }

    // check diagonals
    if (bingo_card[0][0] == 0 && bingo_card[1][1] == 0 && bingo_card[2][2] == 0 &&
        bingo_card[3][3] == 0 && bingo_card[4][4] == 0) {
        return true;
    }

    if (bingo_card[0][4] == 0 && bingo_card[1][3] == 0 && bingo_card[2][2] == 0 &&
        bingo_card[3][1] == 0 && bingo_card[4][0] == 0) {
        return true;
    }

    return false;
}

void create_bingo_numbers(int *bingo_numbers, int total_numbers) {
    for (int i = 0; i < total_numbers; i++) {
        bingo_numbers[i] = i + 1;
    }

    // Shuffle the bingo numbers array
    for (int i = total_numbers - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = bingo_numbers[i];
        bingo_numbers[i] = bingo_numbers[j];
        bingo_numbers[j] = temp;
    }
}

int main() {
    srand(time(NULL));  // Seed random number generator
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    int bingo_numbers[MAX_NUMBER];
    create_bingo_numbers(bingo_numbers, MAX_NUMBER);

    initialize_bingo_card(bingo_card);
    print_bingo_card(bingo_card);

    for (int i = 0; i < MAX_NUMBER; i++) {
        int drawn_number = bingo_numbers[i];
        printf("Drawn Number: %d\n", drawn_number);
        mark_number(bingo_card, drawn_number);
        print_bingo_card(bingo_card);

        if (check_bingo(bingo_card)) {
            printf("BINGO! You've won!\n");
            break;
        }
    }

    return 0;
}