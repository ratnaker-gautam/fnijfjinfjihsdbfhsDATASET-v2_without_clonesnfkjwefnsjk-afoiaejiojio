//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLAYERS 6
#define DICE_SIDES 6
#define DICE_MAX_VALUE DICE_SIDES - 1
#define WINNING_SCORE 100
#define NUM_DICE 2
#define NUM_TURNS 10
#define TURN_DELAY 2

int main() {
    srand(time(NULL));
    int players[MAX_PLAYERS];
    int scores[MAX_PLAYERS];
    int turn;
    int player_idx;
    int dice_values[NUM_DICE];
    int i, j, k;
    int roll;
    int total;
    int highest_score;
    int winner;
    int num_winners;

    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i] = i + 1;
        scores[i] = 0;
    }

    for (turn = 1; turn <= NUM_TURNS; turn++) {
        printf("Turn %d\n", turn);
        for (player_idx = 0; player_idx < MAX_PLAYERS; player_idx++) {
            if (scores[player_idx] < WINNING_SCORE) {
                for (i = 0; i < NUM_DICE; i++) {
                    roll = rand() % DICE_SIDES + 1;
                    dice_values[i] = roll;
                    printf("Player %d rolled %d\n", players[player_idx], roll);
                }
                total = 0;
                for (i = 0; i < NUM_DICE; i++) {
                    total += dice_values[i];
                }
                printf("Player %d's total is %d\n", players[player_idx], total);
                scores[player_idx] += total;
            }
        }
        highest_score = scores[0];
        winner = players[0];
        num_winners = 1;
        for (i = 1; i < MAX_PLAYERS; i++) {
            if (scores[i] > highest_score) {
                highest_score = scores[i];
                winner = players[i];
                num_winners = 1;
            } else if (scores[i] == highest_score) {
                num_winners++;
            }
        }
        if (num_winners > 1) {
            printf("Tie between %d players\n", num_winners);
        } else {
            printf("Winner: Player %d with a score of %d\n", winner, highest_score);
        }
        sleep(TURN_DELAY);
    }

    return 0;
}