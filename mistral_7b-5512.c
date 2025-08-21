//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define MAXLINE 1024
#define PLAYER_COUNT 4

struct player {
    int id;
    int steps;
    int socket;
};

struct player players[PLAYER_COUNT];

void handle_client(int client_socket) {
    char buffer[MAXLINE];
    int n;

    while ((n = recv(client_socket, buffer, MAXLINE, 0)) > 0) {
        char command = buffer[0];
        int sender_id = buffer[1];
        int steps;

        switch (command) {
            case 'S':
                sscanf(buffer + 2, "%d", &steps);
                for (int i = 0; i < PLAYER_COUNT; i++) {
                    if (players[i].id == sender_id) {
                        players[i].steps = steps;
                        break;
                    }
                }
                break;
            case 'R':
                for (int i = 0; i < PLAYER_COUNT; i++) {
                    if (players[i].id != sender_id) {
                        snprintf(buffer, MAXLINE, "ID:%d,Steps:%d", players[i].id, players[i].steps);
                        send(client_socket, buffer, strlen(buffer), 0);
                    }
                }
                break;
            default:
                break;
        }
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    memset(players, 0, sizeof(players));

    if ((server_socket = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        client_socket = recvfrom(server_socket, NULL, 0, MSG_WAITALL, (struct sockaddr *)&client_addr, &client_len);

        if (client_socket > 0) {
            int new_player_id = -1;

            for (int i = 0; i < PLAYER_COUNT; i++) {
                if (players[i].socket < 0) {
                    players[i].id = i + 1;
                    players[i].socket = client_socket;
                    new_player_id = i + 1;
                    break;
                }
            }

            if (new_player_id >= 0) {
                printf("New player connected: ID:%d\n", new_player_id);
                handle_client(client_socket);
            } else {
                close(client_socket);
            }
        }
    }

    close(server_socket);
}