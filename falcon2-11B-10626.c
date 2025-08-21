//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define PORT 8080

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, MAX_CLIENTS);

    while (1) {
        client_len = sizeof(client_addr);
        new_socket = accept(server_fd, (struct sockaddr *) &client_addr, &client_len);
        if (new_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Client connected.\n");

        char buffer[256];
        while (1) {
            valread = recv(new_socket, buffer, sizeof(buffer), 0);
            if (valread < 0) {
                perror("recv");
                exit(EXIT_FAILURE);
            }
            printf("Client: %s\n", buffer);
            send(new_socket, "Hello from server!\n", strlen("Hello from server!\n"), 0);
        }
    }
}