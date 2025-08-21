//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define TOTAL_NUMBERS 24

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a bingo card
void print_card(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a card is a winner
int check_winner(int card[ROWS][COLS]) {
    int win[ROWS][COLS] = {{1, 2, 3, 4, 5}, {16, 17, 18, 19, 20}, {31, 32, 33, 34, 35}, {46, 47, 48, 49, 50}, {61, 62, 63, 64, 65}};
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (card[i][j] == win[i][j]) {
                count++;
            }
        }
    }
    return count;
}

// Function to generate a random bingo card
void generate_card(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = rand_num(1, TOTAL_NUMBERS);
        }
    }
}

int main() {
    srand(time(NULL));
    int card[ROWS][COLS];
    generate_card(card);
    print_card(card);
    int win_count = check_winner(card);
    printf("You have %d wins!\n", win_count);
    return 0;
}