//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

int main() {
    int bingo_cards[MAX_ROWS][MAX_COLS];
    int numbers[MAX_NUMBERS];
    int i, j, k, count;
    int player_num;
    char play_again;

    // Initialize random seed
    srand(time(NULL));

    // Generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 75 + 1;
    }

    // Print numbers
    printf("BINGO Numbers:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Initialize bingo cards
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            bingo_cards[i][j] = rand() % 75 + 1;
        }
    }

    // Print bingo cards
    printf("\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", bingo_cards[i][j]);
        }
        printf("\n");
    }

    // Start game
    do {
        printf("\nEnter your number: ");
        scanf("%d", &player_num);

        // Check if number is on card
        for (i = 0; i < MAX_ROWS; i++) {
            for (j = 0; j < MAX_COLS; j++) {
                if (bingo_cards[i][j] == player_num) {
                    bingo_cards[i][j] = 0;
                    count++;
                }
            }
        }

        // Check for BINGO
        for (i = 0; i < MAX_ROWS; i++) {
            for (j = 0; j < MAX_COLS; j++) {
                if (bingo_cards[i][j]!= 0) {
                    count = 0;
                    break;
                }
            }
            if (count == MAX_NUMBERS) {
                printf("\nBINGO! Player %d wins!\n", player_num);
                break;
            }
        }

        // Check for tie
        if (count == MAX_NUMBERS - 1) {
            printf("\nTIE! All players win!\n");
            break;
        }

    } while (1);

    return 0;
}