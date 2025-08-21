//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define SUBNET_SIZE 32
#define IP_LENGTH 15
#define PORT_LENGTH 5
#define MAX_MESSAGE_LENGTH 100

typedef struct player {
    char name[20];
    char ip[IP_LENGTH];
    char port[PORT_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players;

void init_players() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player");
        sprintf(players[i].ip, "192.168.%d.%d", rand() % 256, rand() % 256);
        sprintf(players[i].port, "%d", rand() % 10000 + 10000);
        players[i].score = 0;
    }
    num_players = rand() % MAX_PLAYERS + 1;
}

void print_player(int player_id) {
    printf("Name: %s\n", players[player_id].name);
    printf("IP: %s\n", players[player_id].ip);
    printf("Port: %s\n", players[player_id].port);
    printf("Score: %d\n", players[player_id].score);
}

void send_message(int sender_id, int receiver_id, char* message) {
    printf("%s: %s\n", players[sender_id].name, message);
    printf("%s received a message from %s\n", players[receiver_id].name, players[sender_id].name);
}

void game_loop() {
    char input[MAX_MESSAGE_LENGTH];
    while (1) {
        for (int i = 0; i < num_players; i++) {
            printf("\n%s's turn:\n", players[i].name);
            fgets(input, MAX_MESSAGE_LENGTH, stdin);
            send_message(i, (i + 1) % num_players, input);
        }
    }
}

int main() {
    srand(time(NULL));
    init_players();
    game_loop();
    return 0;
}