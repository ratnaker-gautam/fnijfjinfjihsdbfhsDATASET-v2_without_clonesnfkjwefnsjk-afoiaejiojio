//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {

    int server_socket;
    struct sockaddr_in server_addr;
    int addrlen = sizeof(server_addr);
    int client_socket[MAX_CLIENTS];
    int max_clients = 0;
    int opt = 1;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to an address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, addrlen) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is running on port 8080\n");

    while (1) {
        // Accept a new connection
        int new_socket = accept(server_socket, (struct sockaddr *)&server_addr, (socklen_t*)&addrlen);

        if (new_socket < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        if (max_clients >= MAX_CLIENTS) {
            send(new_socket, "Server is full\n", strlen("Server is full\n"), 0);
            close(new_socket);
            continue;
        }

        client_socket[max_clients] = new_socket;
        max_clients++;

        printf("New client connected\n");
    }

    return 0;
}