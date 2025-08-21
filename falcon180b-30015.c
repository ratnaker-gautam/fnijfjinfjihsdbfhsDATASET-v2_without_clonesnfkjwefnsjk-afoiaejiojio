//Falcon-180B DATASET v1.0 Category: Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 5

struct player {
    char name[20];
    int score;
};

void init_players(struct player *players) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        sprintf(players[i].name, "Player %d", i + 1);
    }
}

void print_scoreboard(struct player *players) {
    printf("\nScoreboard:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void roll_dice(int *dice) {
    *dice = rand() % 6 + 1;
}

int main() {
    srand(time(NULL));

    struct player players[MAX_PLAYERS];
    init_players(players);

    int current_player = 0;
    int current_round = 1;

    while (current_round <= MAX_ROUNDS) {
        printf("Round %d:\n", current_round);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (i == current_player) {
                printf("It's your turn, %s! Press enter to roll the dice.\n", players[i].name);
                scanf("%*c");
                roll_dice(&players[i].score);
                printf("You rolled a %d!\n", players[i].score);
                print_scoreboard(players);
                if (players[i].score == 6) {
                    printf("Congratulations, %s! You won the game!\n", players[i].name);
                    return 0;
                }
            } else {
                printf("%s's turn: ", players[i].name);
            }
        }
        current_player = (current_player + 1) % MAX_PLAYERS;
        current_round++;
    }

    printf("The game is a tie!\n");
    return 0;
}