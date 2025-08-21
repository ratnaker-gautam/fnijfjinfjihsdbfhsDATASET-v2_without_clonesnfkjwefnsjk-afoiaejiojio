//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: protected
/*
 * chat_server.c
 *
 * A simple chat server that allows clients to connect and send messages
 * to each other.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF_SIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char **argv) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    char buf[MAX_BUF_SIZE];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5555);

    // Bind socket to address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        // Get client IP address
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Client %s connected.\n", client_ip);

        // Read client message
        memset(buf, 0, MAX_BUF_SIZE);
        if (read(client_fd, buf, MAX_BUF_SIZE) == -1) {
            perror("read");
            continue;
        }

        // Send message to all clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (i == client_fd) {
                continue;
            }
            if (write(i, buf, strlen(buf)) == -1) {
                perror("write");
                continue;
            }
        }

        // Close client connection
        close(client_fd);
    }

    // Close server socket
    close(server_fd);

    return 0;
}