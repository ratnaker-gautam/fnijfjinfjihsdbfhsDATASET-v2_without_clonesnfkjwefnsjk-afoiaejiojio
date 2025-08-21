//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_BINGO 75
#define NUM_PLAYERS 4

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize bingo card
    int bingo_card[NUM_BINGO];
    for (int i = 0; i < NUM_BINGO; i++) {
        bingo_card[i] = rand() % SIZE;
    }

    // Initialize players
    int players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i] = rand() % NUM_BINGO;
    }

    // Print bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < NUM_BINGO; i++) {
        printf("%d ", bingo_card[i]);
        if (i % SIZE == SIZE - 1) {
            printf("\n");
        }
    }

    // Print players
    printf("\nPlayers:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", players[i] / SIZE * SIZE + j);
        }
        printf("\n");
    }

    // Play bingo
    int num_called = 0;
    while (num_called < NUM_BINGO) {
        int called_number = rand() % SIZE;
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (called_number == players[i] / SIZE * SIZE + called_number % SIZE) {
                printf("Player %d wins!\n", i + 1);
                return 0;
            }
        }
        printf("Called number: %d\n", called_number);
        num_called++;
    }

    return 0;
}