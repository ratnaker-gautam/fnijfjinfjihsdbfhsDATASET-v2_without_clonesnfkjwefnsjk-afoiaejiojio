//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 75

int bingo_card[ROWS][COLS];
int numbers[MAX_NUMBERS];

void generate_card() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingo_card[i][j] = rand() % 15 + 1;
        }
    }
}

void print_card() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }
}

int is_valid_number(int num) {
    return num >= 1 && num <= 15;
}

void generate_numbers() {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 15 + 1;
    }
}

int main() {
    int i, j, k, win;
    char play_again;

    printf("Welcome to Sherlock's Bingo!\n");

    do {
        generate_card();
        print_card();

        printf("\n");
        for (i = 0; i < MAX_NUMBERS; i++) {
            printf("%d ", numbers[i]);
        }
        printf("\n");

        win = 0;
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                for (k = 0; k < MAX_NUMBERS; k++) {
                    if (bingo_card[i][j] == numbers[k]) {
                        bingo_card[i][j] = 0;
                        win++;
                        break;
                    }
                }
            }
        }

        if (win == 25) {
            printf("\nCongratulations! You've won Sherlock's Bingo!\n");
        } else {
            printf("\nSorry, you haven't won this time.\n");
        }

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &play_again);

    } while (play_again == 'y' || play_again == 'Y');

    return 0;
}