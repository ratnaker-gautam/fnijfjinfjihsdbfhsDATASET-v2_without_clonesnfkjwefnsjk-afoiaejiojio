//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 2048

void error_handling(char *message);

int main() {
    int listening_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(listening_socket, BACKLOG) == -1) {
        error_handling("listen failed");
    }

    while (1) {
        new_socket = accept(listening_socket, (struct sockaddr *)&client_addr, (socklen_t *)&addrlen);
        if (new_socket == -1) {
            error_handling("accept failed");
        }
        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            if (recv(new_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                error_handling("recv failed");
                break;
            }
            printf("Received message: %s\n", buffer);

            if (send(new_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                error_handling("send failed");
                break;
            }
        }

        close(new_socket);
    }

    close(listening_socket);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}