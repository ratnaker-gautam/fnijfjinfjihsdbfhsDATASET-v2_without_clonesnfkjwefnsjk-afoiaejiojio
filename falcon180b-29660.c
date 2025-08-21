//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[20];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players;

void initialize_players() {
    num_players = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
    }
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Sorry, too many players!\n");
        return;
    }
    strcpy(players[num_players].name, name);
    num_players++;
}

void send_message(int player_id, char* message) {
    printf("Player %d: %s\n", player_id, message);
}

void update_scores() {
    for (int i = 0; i < num_players; i++) {
        printf("Player %d score: %d\n", i, players[i].score);
    }
}

void main() {
    initialize_players();
    int choice;
    while (1) {
        printf("1. Add player\n2. Send message\n3. Update scores\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char name[20];
            printf("Enter player name: ");
            scanf("%s", name);
            add_player(name);
            break;
        case 2:
            int player_id;
            char message[MAX_MESSAGE_LENGTH];
            printf("Enter player ID: ");
            scanf("%d", &player_id);
            printf("Enter message: ");
            scanf("%s", message);
            send_message(player_id, message);
            break;
        case 3:
            update_scores();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
}