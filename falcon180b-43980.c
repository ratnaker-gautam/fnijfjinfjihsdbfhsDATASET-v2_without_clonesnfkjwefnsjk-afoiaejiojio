//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 25

void generate_bingo_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card[i][j] = rand() % MAX_NUMBERS + 1;
        }
    }
}

void print_bingo_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int is_bingo(int card[MAX_ROWS][MAX_COLS]) {
    int i, j, k;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            for (k = 0; k < MAX_COLS; k++) {
                if (card[i][j] == card[i][k]) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    int bingo_card[MAX_ROWS][MAX_COLS];
    int i, j, k;
    srand(time(NULL));
    generate_bingo_card(bingo_card);
    printf("Your bingo card:\n");
    print_bingo_card(bingo_card);
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            for (k = 0; k < MAX_COLS; k++) {
                if (bingo_card[i][j] == bingo_card[i][k]) {
                    printf("Bingo! You win!\n");
                    return 0;
                }
            }
        }
    }
    printf("Sorry, you didn't win.\n");
    return 0;
}