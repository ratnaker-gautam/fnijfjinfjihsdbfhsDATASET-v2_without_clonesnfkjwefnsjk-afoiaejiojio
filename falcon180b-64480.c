//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_REQUEST_SIZE 1024
#define MAX_REQUEST_HEADERS 20
#define SERVER_PORT 80
#define SERVER_ADDRESS "localhost"

int main(int argc, char **argv) {
    int listener = 0, client = 0;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(struct sockaddr_in);

    // Create socket for listening
    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set options on socket
    int opt = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);
    if (bind(listener, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listener, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept incoming connection
        socklen_t client_size = sizeof(client_addr);
        client = accept(listener, (struct sockaddr *)&client_addr, &client_size);
        if (client == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Fork a child process to handle the request
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            // Child process
            char buffer[MAX_LINE];
            while (fgets(buffer, MAX_LINE, stdin)!= NULL) {
                // Send request to server
                send(client, buffer, strlen(buffer), 0);
            }
            close(client);
            exit(EXIT_SUCCESS);
        } else {
            // Parent process
            close(client);
            wait(NULL);
        }
    }

    return 0;
}