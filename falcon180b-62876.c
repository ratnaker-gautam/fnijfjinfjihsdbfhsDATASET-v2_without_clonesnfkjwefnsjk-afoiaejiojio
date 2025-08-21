//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 100
#define MAX_CHAT_MSG 1000
#define MAX_INPUT_LEN 1000

struct player {
    char name[MAX_INPUT_LEN];
    int score;
};

struct message {
    char sender[MAX_INPUT_LEN];
    char msg[MAX_CHAT_MSG];
};

int num_players;
struct player players[MAX_PLAYERS];
int max_score;

void init() {
    num_players = 0;
    max_score = 0;
}

void add_player(char *name) {
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void send_message(char *sender, char *msg) {
    struct message msg_data;
    strcpy(msg_data.sender, sender);
    strcpy(msg_data.msg, msg);
    printf("Message from %s: %s\n", msg_data.sender, msg_data.msg);
}

void update_score(char *name, int score) {
    int i;
    for (i = 0; i < num_players; i++) {
        if (strcmp(players[i].name, name) == 0) {
            players[i].score = score;
            if (score > max_score) {
                max_score = score;
            }
            break;
        }
    }
}

void print_scores() {
    printf("Scores:\n");
    printf("Name\tScore\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s\t%d\n", players[i].name, players[i].score);
    }
    printf("\nMax Score: %d\n", max_score);
}

int main() {
    init();

    char msg[MAX_INPUT_LEN];
    while (1) {
        printf("Enter message: ");
        fgets(msg, MAX_INPUT_LEN, stdin);
        if (strncmp(msg, "/add", 4) == 0) {
            char *name = strtok(msg, " ");
            if (name == NULL) {
                printf("Invalid name\n");
            } else {
                add_player(name);
            }
        } else if (strncmp(msg, "/score", 6) == 0) {
            char *name = strtok(msg, " ");
            int score = atoi(strtok(NULL, " "));
            update_score(name, score);
        } else if (strncmp(msg, "/scores", 7) == 0) {
            print_scores();
        } else {
            send_message("SERVER", msg);
        }
    }

    return 0;
}