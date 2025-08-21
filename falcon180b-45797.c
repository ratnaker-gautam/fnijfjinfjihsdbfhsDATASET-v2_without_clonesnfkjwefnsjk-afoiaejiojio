//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BACKLOG 10
#define MAX_LINE 1000

int main(int argc, char *argv[]) {
    int listening_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char *message = "Welcome to the server!\n";

    // Create socket
    if ((listening_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(listening_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket
    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listening_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(listening_socket, (struct sockaddr *)&client_addr, sizeof(client_addr))) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(client_socket, message, strlen(message), 0);
        close(client_socket);
    }

    return 0;
}