//Falcon-180B DATASET v1.0 Category: Chat server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen = sizeof(client_addr);
    int opt = TRUE;
    char buffer[BUFFER_SIZE];

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        fprintf(stderr, "socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt));

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(listen_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        fprintf(stderr, "bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen on the socket
    if (listen(listen_fd, BACKLOG) < 0) {
        fprintf(stderr, "listen failed");
        exit(EXIT_FAILURE);
    }

    fprintf(stdout, "Server started on port %d\n", PORT);

    while (TRUE) {
        // Accept a connection
        conn_fd = accept(listen_fd, (struct sockaddr *) &client_addr, &addrlen);
        if (conn_fd < 0) {
            fprintf(stderr, "accept failed");
            exit(EXIT_FAILURE);
        }

        fprintf(stdout, "Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive messages from client
        while (TRUE) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(conn_fd, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            fprintf(stdout, "Received message: %s", buffer);

            // Send message back to client
            send(conn_fd, buffer, strlen(buffer), 0);
        }

        // Close the connection
        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}