//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 32
#define MAX_MSG_LENGTH 128
#define PORT 55555

typedef struct {
    int socket;
    char name[MAX_NAME_LENGTH];
    struct sockaddr_in addr;
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;
int sockfd;
struct sockaddr_in server_addr;

void init_server() {
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }
}

void add_player(Player *player) {
    if (num_players >= MAX_PLAYERS) {
        printf("Server full!\n");
        return;
    }

    players[num_players++] = *player;
}

void handle_client() {
    char buf[MAX_MSG_LENGTH];
    socklen_t addrlen;
    Player player;

    while (1) {
        memset(buf, 0, sizeof(buf));
        addrlen = sizeof(player.addr);

        if (recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *) &player.addr, &addrlen) == -1) {
            perror("recvfrom");
            exit(1);
        }

        if (strncmp(buf, "JOIN", 4) == 0) {
            strncpy(player.name, buf + 5, MAX_NAME_LENGTH - 1);
            add_player(&player);
            printf("Player %s joined!\n", player.name);
        } else if (strncmp(buf, "MSG", 3) == 0) {
            printf("%s: %s\n", player.name, buf + 4);
        } else if (strncmp(buf, "PING", 4) == 0) {
            sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *) &player.addr, addrlen);
        }
    }
}

int main() {
    init_server();
    handle_client();

    return 0;
}