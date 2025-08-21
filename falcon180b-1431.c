//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Sorry, maximum number of players reached.\n");
        return;
    }

    int len = strlen(name);
    if (len > MAX_NAME_LENGTH - 1) {
        printf("Name too long.\n");
        return;
    }

    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void display_scoreboard() {
    printf("Scoreboard:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%d. %s: %d\n", i+1, players[i].name, players[i].score);
    }
}

void start_game() {
    char input[100];
    while (1) {
        printf("Enter your move: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            printf("Player %s has quit the game.\n", players[0].name);
            break;
        } else if (strcmp(input, "score") == 0) {
            display_scoreboard();
        } else {
            printf("Invalid move.\n");
        }
    }
}

int main() {
    printf("Welcome to the game!\n");

    char name[MAX_NAME_LENGTH];
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    add_player(name);

    start_game();

    return 0;
}