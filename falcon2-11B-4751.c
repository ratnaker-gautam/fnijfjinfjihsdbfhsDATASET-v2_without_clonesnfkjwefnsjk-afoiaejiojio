//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_PLAYERS 4
#define MAX_ROUNDS 100

typedef struct {
    int player_num;
    int score;
} Player;

typedef struct {
    int round_num;
    int winner;
    int loser;
} Round;

int main(int argc, char *argv[]) {
    // Initialize players
    Player players[NUM_PLAYERS] = {
        {1, 0},
        {2, 0},
        {3, 0},
        {4, 0},
    };

    // Initialize rounds
    Round rounds[MAX_ROUNDS];
    for (int i = 0; i < MAX_ROUNDS; i++) {
        rounds[i].round_num = i + 1;
        rounds[i].winner = -1;
        rounds[i].loser = -1;
    }

    // Game loop
    for (int round_num = 1; round_num <= MAX_ROUNDS; round_num++) {
        // Print current round number
        printf("Round %d:\n", round_num);

        // Randomly select two players
        int player1 = rand() % NUM_PLAYERS;
        int player2 = rand() % NUM_PLAYERS;
        while (player1 == player2) {
            player2 = rand() % NUM_PLAYERS;
        }

        // Start game
        printf("Player %d starts the game!\n", player1);
        printf("Player %d starts the game!\n", player2);

        // Randomly select outcome
        int outcome = rand() % 2;
        if (outcome == 0) {
            printf("Player %d wins the game!\n", player1);
            players[player1].score++;
            rounds[round_num].winner = player1;
            rounds[round_num].loser = player2;
        } else {
            printf("Player %d wins the game!\n", player2);
            players[player2].score++;
            rounds[round_num].winner = player2;
            rounds[round_num].loser = player1;
        }

        // Print winner and loser
        printf("Winner: Player %d\n", rounds[round_num].winner);
        printf("Loser: Player %d\n", rounds[round_num].loser);

        // Print final scores
        printf("Final scores:\n");
        for (int i = 0; i < NUM_PLAYERS; i++) {
            printf("Player %d: %d\n", i + 1, players[i].score);
        }

        // Check for winner
        int max_score = 0;
        int winner_index = -1;
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (players[i].score > max_score) {
                max_score = players[i].score;
                winner_index = i;
            }
        }

        // Print winner
        if (winner_index!= -1) {
            printf("Congratulations! Player %d wins the game!\n", winner_index + 1);
        } else {
            printf("No winner this time...\n");
        }

        // Reset scores
        for (int i = 0; i < NUM_PLAYERS; i++) {
            players[i].score = 0;
        }

        // Check for end of game
        if (round_num == MAX_ROUNDS) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}