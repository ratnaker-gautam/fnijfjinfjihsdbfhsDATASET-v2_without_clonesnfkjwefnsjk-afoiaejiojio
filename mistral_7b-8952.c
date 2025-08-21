//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define MIN_ROLL 1
#define MAX_ROLL 6

typedef struct {
    int player_num;
    int total_points;
} Player;

void print_players(Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: %d points\n", players[i].player_num, players[i].total_points);
    }
}

int roll_dice() {
    return rand() % (MAX_ROLL - MIN_ROLL + 1) + MIN_ROLL;
}

int main() {
    srand(time(NULL));
    Player players[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].player_num = i + 1;
        players[i].total_points = 0;
    }

    int round = 1;
    while (1) {
        printf("\nROUND %d\n", round++);
        for (int i = 0; i < NUM_PLAYERS; i++) {
            int roll = roll_dice();
            printf("Player %d rolled a %d\n", players[i].player_num, roll);
            players[i].total_points += roll;
            if (players[i].total_points >= 20) {
                printf("Player %d wins the round with %d points!\n\n", players[i].player_num, players[i].total_points);
                print_players(players);
                int winner = players[i].player_num;
                for (int j = 0; j < NUM_PLAYERS; j++) {
                    if (players[j].total_points > players[winner - 1].total_points) {
                        winner = players[j].player_num;
                    }
                }
                printf("Player %d is the overall winner!\n", winner);
                return 0;
            }
        }
    }

    return 0;
}