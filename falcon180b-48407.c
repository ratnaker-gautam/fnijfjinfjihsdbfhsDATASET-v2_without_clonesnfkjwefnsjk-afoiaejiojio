//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Ada Lovelace
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listening_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        error_handling("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listening_socket, BACKLOG) < 0) {
        error_handling("listen");
        exit(EXIT_FAILURE);
    }

    printf("The server is running...\n");

    while (TRUE) {
        new_socket = accept(listening_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (new_socket == -1) {
            error_handling("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        if (recv(new_socket, buffer, sizeof(buffer), 0) <= 0) {
            error_handling("recv");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        send(new_socket, "ACK", strlen("ACK"), 0);
        close(new_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}