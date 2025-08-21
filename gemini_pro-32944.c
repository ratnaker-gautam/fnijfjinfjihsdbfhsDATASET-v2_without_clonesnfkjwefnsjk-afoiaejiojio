//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 32

typedef struct {
    int sockfd;
    char name[MAX_NAME_LENGTH];
    int score;
} player;

player players[MAX_PLAYERS];
int num_players;

void send_message(char *message, int player_index) {
    send(players[player_index].sockfd, message, strlen(message), 0);
}

void send_message_to_all(char *message) {
    for (int i = 0; i < num_players; i++) {
        send_message(message, i);
    }
}

void handle_new_player(int new_sockfd) {
    if (num_players >= MAX_PLAYERS) {
        send(new_sockfd, "Server full\n", 11, 0);
        close(new_sockfd);
        return;
    }

    char name[MAX_NAME_LENGTH];
    recv(new_sockfd, name, MAX_NAME_LENGTH, 0);

    players[num_players].sockfd = new_sockfd;
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;

    num_players++;

    send_message_to_all(name);
}

void handle_message(char *message, int player_index) {
    if (strcmp(message, "roll") == 0) {
        int roll = rand() % 6 + 1;
        char message[32];
        sprintf(message, "%s rolled a %d\n", players[player_index].name, roll);
        send_message_to_all(message);
    } else if (strcmp(message, "quit") == 0) {
        send_message_to_all(players[player_index].name);
        close(players[player_index].sockfd);
        players[player_index] = players[num_players - 1];
        num_players--;
    }
}

int main() {
    int sockfd, new_sockfd, client_addr_len;
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        client_addr_len = sizeof(client_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
        if (new_sockfd < 0) {
            perror("accept");
            continue;
        }

        handle_new_player(new_sockfd);

        char message[1024];
        while (1) {
            memset(message, 0, sizeof(message));
            recv(new_sockfd, message, 1024, 0);
            handle_message(message, new_sockfd);
        }
    }

    close(sockfd);
    return 0;
}