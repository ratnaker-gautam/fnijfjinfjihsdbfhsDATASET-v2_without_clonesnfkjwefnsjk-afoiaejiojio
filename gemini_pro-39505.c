//GEMINI-pro DATASET v1.0 Category: Educational ; Style: multiplayer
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
#define MAX_USERNAME_LENGTH 32

typedef struct player {
    int socket;
    char username[MAX_USERNAME_LENGTH];
    int score;
} player;

player players[MAX_PLAYERS];
int num_players = 0;

void send_message(int socket, char *message) {
    send(socket, message, strlen(message), 0);
}

void broadcast_message(char *message) {
    for (int i = 0; i < num_players; i++) {
        send_message(players[i].socket, message);
    }
}

void handle_new_connection(int server_socket) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        perror("accept");
        return;
    }

    if (num_players >= MAX_PLAYERS) {
        send_message(client_socket, "Server is full");
        close(client_socket);
        return;
    }

    char username[MAX_USERNAME_LENGTH];
    recv(client_socket, username, MAX_USERNAME_LENGTH, 0);

    players[num_players].socket = client_socket;
    strcpy(players[num_players].username, username);
    players[num_players].score = 0;
    num_players++;

    char message[128];
    sprintf(message, "%s has joined the game", username);
    broadcast_message(message);
}

void handle_client_message(int client_socket) {
    char message[128];
    recv(client_socket, message, 128, 0);

    if (strcmp(message, "quit") == 0) {
        close(client_socket);
        for (int i = 0; i < num_players; i++) {
            if (players[i].socket == client_socket) {
                players[i] = players[num_players - 1];
                num_players--;
                break;
            }
        }

        char message[128];
        sprintf(message, "%s has left the game", players[num_players].username);
        broadcast_message(message);
    } else {
        broadcast_message(message);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        return 1;
    }

    fd_set read_fds;
    while (1) {
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);
        for (int i = 0; i < num_players; i++) {
            FD_SET(players[i].socket, &read_fds);
        }

        int max_fd = server_socket;
        for (int i = 0; i < num_players; i++) {
            if (players[i].socket > max_fd) {
                max_fd = players[i].socket;
            }
        }

        int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (activity < 0) {
            perror("select");
            return 1;
        }

        if (FD_ISSET(server_socket, &read_fds)) {
            handle_new_connection(server_socket);
        }

        for (int i = 0; i < num_players; i++) {
            if (FD_ISSET(players[i].socket, &read_fds)) {
                handle_client_message(players[i].socket);
            }
        }
    }

    return 0;
}