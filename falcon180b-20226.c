//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct player {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players;

void init_players() {
    num_players = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        strcpy(players[i].name, "");
    }
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Sorry, maximum number of players reached.\n");
        return;
    }
    strcpy(players[num_players].name, name);
    num_players++;
}

void display_scoreboard() {
    printf("Scoreboard:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    init_players();
    char input[MAX_MESSAGE_LENGTH];
    while (1) {
        printf("Enter your name (max %d characters): ", MAX_NAME_LENGTH - 1);
        scanf("%s", input);
        add_player(input);
        printf("Welcome, %s! Type'score' to see the scoreboard.\n", input);
        while (1) {
            printf("> ");
            fgets(input, MAX_MESSAGE_LENGTH, stdin);
            char* command = strtok(input, " ");
            if (strcmp(command, "score") == 0) {
                display_scoreboard();
            } else if (strcmp(command, "quit") == 0) {
                break;
            } else {
                printf("Invalid command.\n");
            }
        }
    }
    return 0;
}