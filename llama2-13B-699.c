//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_PLAYERS 2

struct player {
    int sock;
    char name[50];
    int ports[PORT_RANGE];
};

void init_players(struct player *players, int num_players) {
    int i;
    for (i = 0; i < num_players; i++) {
        players[i].sock = socket(AF_INET, SOCK_STREAM, 0);
        players[i].name[0] = '\0';
        players[i].ports[0] = 0;
    }
}

void handle_connect(struct player *player) {
    char buffer[512];
    int len;

    // Print player's name and list of open ports
    printf("Player %s has connected\n", player->name);
    len = snprintf(buffer, 512, "My ports: %d", player->ports[0]);
    send(player->sock, buffer, len, 0);
}

void handle_disconnect(struct player *player) {
    char buffer[512];
    int len;

    // Print player's name and list of open ports
    printf("Player %s has disconnected\n", player->name);
    len = snprintf(buffer, 512, "My ports: %d", player->ports[0]);
    send(player->sock, buffer, len, 0);
}

void scan_ports(struct player *player) {
    int i, j;
    for (i = 1; i < PORT_RANGE; i++) {
        for (j = 1; j < MAX_PLAYERS; j++) {
            if (player->ports[i] == 0) {
                // Try to connect to the other player's port
                struct sockaddr_in addr;
                addr.sin_family = AF_INET;
                addr.sin_port = htons(i);
                addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Use loopback address

                player->ports[i] = socket(AF_INET, SOCK_STREAM, 0);
                if (connect(player->ports[i], (struct sockaddr *)&addr, sizeof(addr)) == 0) {
                    // If successful, mark the port as open
                    player->ports[i] = 1;
                }
            }
        }
    }
}

int main() {
    struct player players[MAX_PLAYERS];
    int num_players = 0;

    // Initialize players
    init_players(players, MAX_PLAYERS);

    // Start the game loop
    while (1) {
        // Scan ports for all players
        for (int i = 0; i < MAX_PLAYERS; i++) {
            scan_ports(players + i);
        }

        // Handle connect and disconnect events
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].sock != -1) {
                handle_connect(players + i);
            } else {
                handle_disconnect(players + i);
            }
        }

        // Sleep for a bit before continuing
        sleep(1);
    }

    return 0;
}