//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_BALLS 75

int main() {
    int bingo_card[MAX_ROWS][MAX_COLS] = {0};
    int called_balls[NUM_BALLS] = {0};
    int num_called_balls = 0;
    int i, j, k;
    int player_won = 0;
    int player_num;
    char play_again;

    // Initialize random seed
    srand(time(NULL));

    // Generate a unique bingo card for each player
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            bingo_card[i][j] = rand() % 15 + 1;
        }
    }

    // Call bingo balls
    for (k = 0; k < NUM_BALLS; k++) {
        called_balls[k] = rand() % 15 + 1;
        printf("Bingo ball %d: %d\n", k+1, called_balls[k]);
        num_called_balls++;

        // Check if player won
        for (i = 0; i < MAX_ROWS; i++) {
            for (j = 0; j < MAX_COLS; j++) {
                if (bingo_card[i][j] == called_balls[k]) {
                    bingo_card[i][j] = 0;
                    player_won = 1;
                }
            }
        }

        // Check if game is over
        if (player_won == 1) {
            printf("Congratulations, player %d wins!\n", k+1);
            break;
        }
    }

    // Check if player wants to play again
    printf("Do you want to play again? (y/n): ");
    scanf(" %c", &play_again);
    if (play_again == 'y') {
        main();
    } else {
        return 0;
    }
}