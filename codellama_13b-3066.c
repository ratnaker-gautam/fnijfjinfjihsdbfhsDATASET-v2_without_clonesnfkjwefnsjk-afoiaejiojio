//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
/*
 * Bingo Simulator
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_TOTAL_CARDS 100

typedef struct {
    int num[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize bingo cards
    BingoCard cards[BINGO_TOTAL_CARDS];
    for (int i = 0; i < BINGO_TOTAL_CARDS; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                cards[i].num[j][k] = rand() % 75 + 1;
                cards[i].marked[j][k] = 0;
            }
        }
    }

    // Shuffle bingo cards
    for (int i = 0; i < BINGO_TOTAL_CARDS; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                int index = rand() % BINGO_TOTAL_CARDS;
                int temp = cards[i].num[j][k];
                cards[i].num[j][k] = cards[index].num[j][k];
                cards[index].num[j][k] = temp;
            }
        }
    }

    // Display bingo cards
    for (int i = 0; i < BINGO_TOTAL_CARDS; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                printf("%2d ", cards[i].num[j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    // Mark numbers
    int num;
    while (1) {
        printf("Enter a number: ");
        scanf("%d", &num);
        for (int i = 0; i < BINGO_TOTAL_CARDS; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                for (int k = 0; k < BINGO_SIZE; k++) {
                    if (cards[i].num[j][k] == num) {
                        cards[i].marked[j][k] = 1;
                    }
                }
            }
        }

        // Check for bingo
        for (int i = 0; i < BINGO_TOTAL_CARDS; i++) {
            int bingo = 1;
            for (int j = 0; j < BINGO_SIZE; j++) {
                for (int k = 0; k < BINGO_SIZE; k++) {
                    if (cards[i].marked[j][k] == 0) {
                        bingo = 0;
                    }
                }
            }
            if (bingo) {
                printf("Bingo! Card %d has won!\n", i);
                return 0;
            }
        }
    }

    return 0;
}