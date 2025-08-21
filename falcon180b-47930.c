//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_NUMBERS 25

void print_bingo_card(char card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_card(char card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            card[i][j] = (char) ('A' + rand() % 26);
        }
    }
}

int check_win_condition(char card[ROWS][COLS]) {
    int i, j, k;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS - 4; j++) {
            for (k = 0; k < 5; k++) {
                if (card[i][j + k]!= card[i][j]) {
                    break;
                }
            }
            if (k == 5) {
                return 1;
            }
        }
    }
    for (i = 0; i < COLS; i++) {
        for (j = 0; j < ROWS - 4; j++) {
            for (k = 0; k < 5; k++) {
                if (card[j + k][i]!= card[j][i]) {
                    break;
                }
            }
            if (k == 5) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char bingo_card[ROWS][COLS];
    generate_bingo_card(bingo_card);
    print_bingo_card(bingo_card);
    int called_numbers = 0;
    while (called_numbers < MAX_NUMBERS) {
        int num = rand() % 26 + 'A';
        printf("Called number: %c\n", num);
        called_numbers++;
        if (check_win_condition(bingo_card)) {
            printf("Congratulations! You won!\n");
            break;
        }
    }
    return 0;
}