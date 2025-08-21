//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 10
#define MAX_ALIENS 100

struct player {
    char name[20];
    int score;
};

void init_players(struct player players[]) {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player");
        players[i].score = 0;
    }
}

void print_players(struct player players[]) {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void init_aliens(int aliens[]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i] = rand() % 100;
    }
}

int main() {
    srand(time(NULL));
    struct player players[MAX_PLAYERS];
    init_players(players);
    int aliens[MAX_ALIENS];
    init_aliens(aliens);

    int num_players = 0;
    while (num_players < MAX_PLAYERS) {
        printf("Enter your name: ");
        scanf("%s", players[num_players].name);
        num_players++;
    }

    int num_rounds = 0;
    while (num_rounds < MAX_ROUNDS) {
        int i;
        for (i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i] > 0) {
                int j;
                for (j = 0; j < num_players; j++) {
                    if (players[j].score < aliens[i]) {
                        players[j].score += aliens[i];
                        aliens[i] = 0;
                        break;
                    }
                }
            }
        }

        printf("Round %d:\n", num_rounds + 1);
        print_players(players);

        if (num_rounds < MAX_ROUNDS - 1) {
            printf("Press enter to continue...\n");
            getchar();
        }

        num_rounds++;
    }

    printf("Game Over!\n");
    return 0;
}