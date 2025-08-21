//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE   1
#define FALSE  0
#define PORT 8080

int main(int argc, char *argv[]) {
    int listening_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == 0) {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listening_socket, 5) < 0) {
        printf("Error listening on socket\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        new_socket = accept(listening_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (new_socket < 0) {
            printf("Error accepting connection\n");
            exit(EXIT_FAILURE);
        }

        printf("New client connected\n");

        char message[1024];
        memset(message, 0, sizeof(message));

        if (recv(new_socket, message, sizeof(message), 0) <= 0) {
            printf("Error receiving data from client\n");
            exit(EXIT_FAILURE);
        }

        printf("Message received: %s\n", message);

        close(new_socket);
    }

    close(listening_socket);
    return 0;
}