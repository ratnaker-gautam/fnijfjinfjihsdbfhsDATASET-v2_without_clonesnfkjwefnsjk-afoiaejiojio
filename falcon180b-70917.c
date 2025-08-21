//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 5

int main() {
    int listening_socket, new_socket;
    int opt = TRUE;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listening_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (TRUE) {
        new_socket = accept(listening_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (new_socket == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        int bytes_received = recv(new_socket, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received message: %s\n", buffer);

        send(new_socket, "Hello World!", strlen("Hello World!"), 0);
        close(new_socket);
    }

    return 0;
}