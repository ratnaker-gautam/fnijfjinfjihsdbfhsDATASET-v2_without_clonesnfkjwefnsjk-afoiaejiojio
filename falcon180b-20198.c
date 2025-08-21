//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_BALLS 75

int main() {
    int bingo_cards[SIZE][SIZE];
    int balls[NUM_BALLS];
    int num_balls_drawn;
    int i, j, k;
    int player_num;
    char play_again;

    srand(time(NULL));

    // Initialize bingo cards
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            bingo_cards[i][j] = rand() % 100;
        }
    }

    // Initialize balls
    for (k = 0; k < NUM_BALLS; k++) {
        balls[k] = rand() % 100;
    }

    // Ask player how many cards they want to play
    printf("How many cards do you want to play? ");
    scanf("%d", &player_num);

    // Play bingo
    for (k = 0; k < NUM_BALLS; k++) {
        printf("Bingo ball %d: %d\n", k + 1, balls[k]);
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (bingo_cards[i][j] == balls[k]) {
                    bingo_cards[i][j] = -1;
                }
            }
        }
    }

    // Check for winners
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (bingo_cards[i][j]!= -1) {
                goto no_winner;
            }
        }
    }

    printf("We have a winner!\n");

    return 0;

no_winner:
    printf("No winner.\n");

    // Ask player if they want to play again
    printf("Do you want to play again? (y/n) ");
    scanf(" %c", &play_again);

    if (play_again == 'y' || play_again == 'Y') {
        main();
    }

    return 0;
}