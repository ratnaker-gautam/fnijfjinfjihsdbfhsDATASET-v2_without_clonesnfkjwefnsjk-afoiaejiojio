//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: single-threaded
/*
 * chatserver.c
 *
 * A simple chat server that listens for incoming connections
 * and sends/receives messages from clients.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_LEN 1024

int main() {
    // Create a socket for the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set the port and IP for the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the IP and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connections
    int client_socket[MAX_CLIENTS];
    struct sockaddr_in client_addr[MAX_CLIENTS];
    socklen_t client_len = sizeof(client_addr);
    int i;
    for (i = 0; i < MAX_CLIENTS; i++) {
        client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], &client_len);
        if (client_socket[i] < 0) {
            perror("accept failed");
            exit(1);
        }
        printf("Client %d connected\n", i);
    }

    // Receive and send messages
    char msg[MAX_MSG_LEN];
    int n;
    while (1) {
        // Receive a message from a client
        n = recv(client_socket[0], msg, MAX_MSG_LEN, 0);
        if (n < 0) {
            perror("recv failed");
            exit(1);
        }

        // Send the message to all clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            send(client_socket[i], msg, n, 0);
        }
    }

    // Close the sockets
    for (i = 0; i < MAX_CLIENTS; i++) {
        close(client_socket[i]);
    }
    close(server_socket);

    return 0;
}