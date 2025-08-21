//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 1024
#define SERVER_PORT 8080

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    // create server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    // bind server socket to address
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen to server socket for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", SERVER_PORT);

    while (1) {
        // accept incoming connection
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // receive message from client
        if (recv(client_fd, buffer, BUF_SIZE, 0) < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // print received message
        printf("Client sent: %s\n", buffer);

        // send reply to client
        if (send(client_fd, "Hello, client!", 14, 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // close connection with client
        if (close(client_fd) < 0) {
            perror("close failed");
            exit(EXIT_FAILURE);
        }
    }

    // close server socket
    if (close(server_fd) < 0) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}