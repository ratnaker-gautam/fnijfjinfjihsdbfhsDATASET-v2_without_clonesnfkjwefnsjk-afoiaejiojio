//Falcon-180B DATASET v1.0 Category: Chat server ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, new_socket;
    int max_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);
    int client_socket[MAX_CLIENTS];
    int i, j, max_client = 0;

    // create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set socket options
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // listen to socket
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening to socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // accept new connection
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (new_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (max_client == MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(new_socket);
            continue;
        }

        client_socket[max_client] = new_socket;
        max_client++;

        send(new_socket, "Welcome to the chat server!\n", strlen("Welcome to the chat server!\n"), 0);

        // broadcast new client to all connected clients
        for (i = 0; i < max_client; i++) {
            if (i!= new_socket) {
                send(client_socket[i], "New client connected.\n", strlen("New client connected.\n"), 0);
            }
        }
    }

    return 0;
}