//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_BALLS 75

int main() {
    int bingo_cards[SIZE][SIZE];
    int balls[NUM_BALLS];
    int i, j, k;
    int num_players;
    int player_wins[SIZE];
    int bingo;
    int card_idx;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            bingo_cards[i][j] = rand() % 100;
        }
    }

    printf("Welcome to Cyberpunk Bingo!\n");

    num_players = rand() % 5 + 1;
    printf("There are %d players in this game.\n", num_players);

    for (i = 0; i < num_players; i++) {
        player_wins[i] = 0;
    }

    printf("Let's start the game!\n");

    for (k = 0; k < NUM_BALLS; k++) {
        balls[k] = rand() % 100;
        printf("%d ", balls[k]);
    }
    printf("\n");

    for (i = 0; i < num_players; i++) {
        card_idx = rand() % SIZE;
        for (j = 0; j < SIZE; j++) {
            if (bingo_cards[card_idx][j] == balls[k]) {
                bingo_cards[card_idx][j] = -1;
                player_wins[i]++;
            }
        }
    }

    bingo = 0;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < SIZE; j++) {
            if (bingo_cards[i][j]!= -1) {
                bingo = 1;
                break;
            }
        }
        if (bingo == 0) {
            printf("Player %d wins!\n", i + 1);
            break;
        }
    }

    if (bingo == 0) {
        printf("No one wins this round.\n");
    }

    return 0;
}