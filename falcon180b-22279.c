//Falcon-180B DATASET v1.0 Category: Networking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[1024];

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

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket < 0) {
            error_handling("accept failed");
        }

        printf("Connection from client: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            printf("Client message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                send(client_socket, "Goodbye!\n", strlen("Goodbye!\n"), 0);
                break;
            }
        }
    }

    close(listen_socket);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}