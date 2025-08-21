//Falcon-180B DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[20];
    char message[MAX_MESSAGE_LENGTH];
} Player;

Player players[MAX_PLAYERS];
int num_players;

void init() {
    srand(time(NULL));
    num_players = 0;
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Maximum number of players reached.\n");
        return;
    }
    strcpy(players[num_players].name, name);
    num_players++;
}

void send_message(int player_id, char* message) {
    if (player_id < 0 || player_id >= num_players) {
        printf("Invalid player ID.\n");
        return;
    }
    strcpy(players[player_id].message, message);
}

void receive_messages() {
    for (int i = 0; i < num_players; i++) {
        printf("%s: %s\n", players[i].name, players[i].message);
    }
}

void encrypt_messages() {
    for (int i = 0; i < num_players; i++) {
        char* message = players[i].message;
        for (int j = 0; j < strlen(message); j++) {
            message[j] = message[j] ^ (rand() % 26) + 'A';
        }
    }
}

int main() {
    init();
    int choice;
    while (1) {
        printf("1. Add player\n2. Send message\n3. Receive messages\n4. Encrypt messages\n5. Exit\n");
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
            receive_messages();
            break;
        case 4:
            encrypt_messages();
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}