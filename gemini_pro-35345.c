//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LEN 16

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} player_t;

player_t players[MAX_PLAYERS];
int num_players = 0;

char *input_prompt = "Enter text: ";
char *output_message = "%s: %s";

void print_players() {
    for (int i = 0; i < num_players; i++) {
        printf("%s (%d points)\n", players[i].name, players[i].score);
    }
}

void add_player(char *name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Maximum number of players reached (%d).\n", MAX_PLAYERS);
        return;
    }

    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void remove_player(char *name) {
    int index = -1;

    for (int i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Player '%s' not found.\n", name);
        return;
    }

    for (int i = index; i < num_players - 1; i++) {
        players[i] = players[i + 1];
    }

    num_players--;
}

void process_text() {
    char input[256];

    while (1) {
        printf("%s", input_prompt);
        fgets(input, sizeof(input), stdin);

        if (input[0] == '\n') {
            break;
        }

        for (int i = 0; i < num_players; i++) {
            printf(output_message, players[i].name, input);
        }
    }
}

int main() {
    char name[MAX_NAME_LEN];

    printf("Welcome to the multiplayer text processor!\n");

    while (1) {
        printf("Enter your name (or type 'exit' to quit): ");
        fgets(name, sizeof(name), stdin);

        if (strcmp(name, "exit\n") == 0) {
            break;
        }

        add_player(name);
    }

    print_players();

    process_text();

    return 0;
}