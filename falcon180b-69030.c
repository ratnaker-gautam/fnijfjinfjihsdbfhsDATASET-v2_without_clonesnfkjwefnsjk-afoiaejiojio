//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_BALLS 75

void print_bingo_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int bingo_cards[MAX_ROWS][MAX_COLS];
    int num_players = 0;
    int player_score[MAX_ROWS][MAX_COLS] = {{0}};
    int i, j, k;

    // Initialize bingo cards with random numbers
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            bingo_cards[i][j] = rand() % NUM_BALLS + 1;
        }
    }

    // Print initial bingo cards
    printf("Initial Bingo Cards:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", bingo_cards[i][j]);
        }
        printf("\n");
    }

    // Simulate game
    while (num_players < MAX_ROWS) {
        int ball = rand() % NUM_BALLS + 1;
        printf("Ball %d has been called.\n", ball);
        for (i = 0; i < MAX_ROWS; i++) {
            for (j = 0; j < MAX_COLS; j++) {
                if (bingo_cards[i][j] == ball) {
                    player_score[i][j]++;
                }
            }
        }
        num_players++;
    }

    // Print final scores
    printf("\nFinal Scores:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", player_score[i][j]);
        }
        printf("\n");
    }

    return 0;
}