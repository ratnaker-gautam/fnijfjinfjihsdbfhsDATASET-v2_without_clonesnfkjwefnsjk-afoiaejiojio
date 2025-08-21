//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main() {
    int listening_socket, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        printf("Socket creation failed\n");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(12345);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening_socket, (struct sockaddr *)&address, sizeof(address)) == -1) {
        printf("Bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listening_socket, 3) == -1) {
        printf("Listen failed\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        client_socket = accept(listening_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            printf("Accept failed\n");
            exit(EXIT_FAILURE);
        }

        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        while (recv(client_socket, buffer, BUFFER_SIZE, 0) > 0) {
            printf("Received message: %s\n", buffer);
        }

        close(client_socket);
    }

    close(listening_socket);
    return 0;
}