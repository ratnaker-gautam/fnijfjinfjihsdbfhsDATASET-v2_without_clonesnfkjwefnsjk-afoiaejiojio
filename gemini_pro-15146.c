//GEMINI-pro DATASET v1.0 Category: Networking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_CLIENTS 100
#define MAX_MESSAGE_LENGTH 1024

struct client {
    int socket_fd;
    struct sockaddr_in address;
};

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    struct client clients[MAX_CLIENTS];
    int num_clients = 0;

    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_address_length = sizeof(client_address);

        int client_fd = accept(server_fd, (struct sockaddr *)&client_address, &client_address_length);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        if (num_clients >= MAX_CLIENTS) {
            close(client_fd);
            continue;
        }

        clients[num_clients].socket_fd = client_fd;
        clients[num_clients].address = client_address;
        num_clients++;

        printf("Client connected from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        char buffer[MAX_MESSAGE_LENGTH];
        while (1) {
            int num_bytes_received = recv(client_fd, buffer, MAX_MESSAGE_LENGTH, 0);
            if (num_bytes_received == -1) {
                perror("recv");
                break;
            } else if (num_bytes_received == 0) {
                printf("Client disconnected: %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                break;
            }

            printf("Received message from client: %s\n", buffer);

            if (send(client_fd, buffer, num_bytes_received, 0) == -1) {
                perror("send");
                break;
            }
        }

        close(client_fd);
        num_clients--;
    }

    close(server_fd);
    return 0;
}