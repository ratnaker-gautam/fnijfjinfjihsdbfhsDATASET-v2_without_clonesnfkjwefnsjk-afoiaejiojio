//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 100
#define MAX_PLAYER_NAME_LENGTH 20
#define MAX_INPUT_LENGTH 100

typedef struct {
    char name[MAX_PLAYER_NAME_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;

void sanitize_input(char* input) {
    int i = 0;
    for (i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i])) {
            input[i] = '\0';
        }
    }
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Error: Maximum number of players reached.\n");
        return;
    }
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void display_players() {
    int i;
    printf("Players:\n");
    for (i = 0; i < num_players; i++) {
        printf("%s - Score: %d\n", players[i].name, players[i].score);
    }
}

void main() {
    int i;
    char input[MAX_INPUT_LENGTH];
    printf("Welcome to the multiplayer game!\n");
    while (1) {
        printf("Enter your name (maximum 20 characters): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        sanitize_input(input);
        if (strlen(input) > MAX_PLAYER_NAME_LENGTH) {
            printf("Error: Name is too long.\n");
            continue;
        }
        add_player(input);
        printf("Welcome to the game, %s!\n", input);
        printf("Enter 'display' to see the list of players or 'quit' to exit:\n");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        sanitize_input(input);
        if (strcmp(input, "display") == 0) {
            display_players();
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Error: Invalid input.\n");
        }
    }
    printf("Thanks for playing!\n");
}