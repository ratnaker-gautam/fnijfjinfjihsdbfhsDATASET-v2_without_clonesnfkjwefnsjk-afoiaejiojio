//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int score;
    char message[MAX_MESSAGE_LENGTH + 1];
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;

void add_player(char *name) {
    if (num_players < MAX_PLAYERS) {
        strcpy(players[num_players].name, name);
        players[num_players].score = 0;
        strcpy(players[num_players].message, "");
        num_players++;
    }
}

void remove_player(char *name) {
    for (int i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            for (int j = i + 1; j < num_players; j++) {
                players[j - 1] = players[j];
            }
            num_players--;
            break;
        }
    }
}

void send_message(char *name, char *message) {
    for (int i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            strcpy(players[i].message, message);
            break;
        }
    }
}

void receive_message(char *name, char *buffer) {
    for (int i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            strcpy(buffer, players[i].message);
            break;
        }
    }
}

void update_score(char *name, int score) {
    for (int i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            players[i].score += score;
            break;
        }
    }
}

int main() {
    char input[100];
    char buffer[100];

    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        if (strncmp(input, "join ", 5) == 0) {
            char *name = input + 5;
            add_player(name);
        } else if (strncmp(input, "leave ", 6) == 0) {
            char *name = input + 6;
            remove_player(name);
        } else if (strncmp(input, "send ", 5) == 0) {
            char *name = input + 5;
            char *message = strchr(name, ' ');
            *message++ = '\0';
            send_message(name, message);
        } else if (strncmp(input, "receive ", 8) == 0) {
            char *name = input + 8;
            receive_message(name, buffer);
            printf("%s: %s\n", name, buffer);
        } else if (strncmp(input, "score ", 6) == 0) {
            char *name = input + 6;
            int score = atoi(strchr(name, ' ') + 1);
            update_score(name, score);
        } else if (strcmp(input, "list\n") == 0) {
            for (int i = 0; i < num_players; i++) {
                printf("%s (%d)\n", players[i].name, players[i].score);
            }
        } else if (strcmp(input, "exit\n") == 0) {
            break;
        }
    }

    return 0;
}