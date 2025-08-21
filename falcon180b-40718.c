//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CONSPIRACIES 100

struct player {
    char name[20];
    int score;
};

struct conspiracy {
    char theory[50];
    int complexity;
};

void generate_conspiracy(struct conspiracy* c) {
    int length = rand() % 50 + 1;
    for (int i = 0; i < length; i++) {
        c->theory[i] = rand() % 26 + 'a';
    }
    c->theory[length] = '\0';
    c->complexity = rand() % 100;
}

int main() {
    srand(time(NULL));

    struct player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        sprintf(players[i].name, "Player %d", i + 1);
    }

    struct conspiracy conspiracies[MAX_CONSPIRACIES];
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    int num_players = rand() % MAX_PLAYERS + 1;
    int num_conspiracies = rand() % MAX_CONSPIRACIES + 1;

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("There are %d players and %d conspiracies.\n", num_players, num_conspiracies);

    for (int i = 0; i < num_players; i++) {
        int index = rand() % MAX_PLAYERS;
        while (players[index].score >= 10) {
            index = (index + 1) % MAX_PLAYERS;
        }
        players[index].score++;
        printf("%s has joined the game!\n", players[index].name);
    }

    for (int i = 0; i < num_conspiracies; i++) {
        int index = rand() % MAX_CONSPIRACIES;
        printf("Conspiracy #%d: %s (Complexity: %d)\n", i + 1, conspiracies[index].theory, conspiracies[index].complexity);
    }

    return 0;
}