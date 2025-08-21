//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: grateful
/*
 * Blessing Dice: A table game where 2 players roll 2 dice each and the one with the highest total wins.
 * The game continues until a player decides to stop rolling.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 2
#define NUM_DICE 2
#define MIN_DICE_VALUE 1
#define MAX_DICE_VALUE 6

int main(void) {
    int player_turn = 0;
    int player_score[NUM_PLAYERS] = {0};
    int dice_roll[NUM_PLAYERS][NUM_DICE];

    srand(time(NULL));

    while (1) {
        printf("Player %d's turn. Press ENTER to roll the dice.\n", player_turn + 1);
        getchar();
        for (int i = 0; i < NUM_DICE; i++) {
            dice_roll[player_turn][i] = rand() % (MAX_DICE_VALUE - MIN_DICE_VALUE + 1) + MIN_DICE_VALUE;
            printf("Dice %d: %d\n", i + 1, dice_roll[player_turn][i]);
        }
        int total = 0;
        for (int i = 0; i < NUM_DICE; i++) {
            total += dice_roll[player_turn][i];
        }
        printf("Player %d rolled a total of %d\n", player_turn + 1, total);
        player_score[player_turn] += total;
        printf("Player %d's score is now %d\n", player_turn + 1, player_score[player_turn]);

        int continue_rolling = 0;
        while (continue_rolling == 0) {
            printf("Press 1 to roll again or any other key to quit: ");
            char input = getchar();
            if (input == '1') {
                continue;
            } else {
                continue_rolling = 1;
            }
        }

        if (player_score[player_turn] >= 100) {
            printf("Player %d has reached 100 points and wins the game!\n", player_turn + 1);
            break;
        }

        player_turn = (player_turn + 1) % NUM_PLAYERS;
    }

    return 0;
}