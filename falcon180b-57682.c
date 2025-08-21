//Falcon-180B DATASET v1.0 Category: Chat server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Chat Server started on port %d\n", PORT);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) == -1) {
            perror("accept");
            exit(1);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            if (recv(client_socket, buffer, BUFFER_SIZE, 0) == 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            buffer[strcspn(buffer, "\r")] = '\0';

            printf("Message from client: %s", buffer);

            send(client_socket, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}