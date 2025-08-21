//Falcon-180B DATASET v1.0 Category: Chat server ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        error_handling("listen failed");
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        socklen_t client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);

        if (client_socket == -1) {
            error_handling("accept failed");
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            printf("Message from client: %s", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
                printf("Send failed");
            }
        }
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}