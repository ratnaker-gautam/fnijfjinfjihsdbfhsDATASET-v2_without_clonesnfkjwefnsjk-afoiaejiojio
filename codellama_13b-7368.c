//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: realistic
/*
 * chat_server.c
 *
 * A simple chat server program that allows multiple clients to connect
 * and exchange messages.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_MSG_SIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char **argv) {
    // Set up the server socket
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the server address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sock, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        exit(1);
    }

    printf("Server listening on port %d\n", 8080);

    // Main server loop
    while (1) {
        // Accept an incoming connection
        int client_sock = accept(server_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept() failed");
            exit(1);
        }

        // Handle the client connection
        handle_client(client_sock);

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(server_sock);

    return 0;
}

void handle_client(int client_sock) {
    // Read the client's message
    char msg[MAX_MSG_SIZE];
    int bytes_read = read(client_sock, msg, MAX_MSG_SIZE);
    if (bytes_read < 0) {
        perror("read() failed");
        exit(1);
    }

    // Print the client's message
    printf("Client message: %s\n", msg);

    // Send a response back to the client
    char response[MAX_MSG_SIZE];
    sprintf(response, "Hello, client! You said: %s", msg);
    int bytes_written = write(client_sock, response, strlen(response));
    if (bytes_written < 0) {
        perror("write() failed");
        exit(1);
    }
}