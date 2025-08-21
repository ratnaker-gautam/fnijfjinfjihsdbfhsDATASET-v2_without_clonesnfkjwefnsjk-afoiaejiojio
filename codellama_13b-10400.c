//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: accurate
// chat_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_SIZE 256

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_MESSAGE_SIZE];

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error("Socket creation error");
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("Bind error");
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        error("Listen error");
    }

    // Loop for incoming connections
    while (1) {
        printf("Waiting for incoming connections...\n");

        // Accept the incoming connection
        client_len = sizeof(client_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (new_sockfd == -1) {
            error("Accept error");
        }

        // Read the incoming message
        if (read(new_sockfd, buffer, MAX_MESSAGE_SIZE) == -1) {
            error("Read error");
        }

        // Print the incoming message
        printf("Received message: %s\n", buffer);

        // Write a message back to the client
        if (write(new_sockfd, "Hello from the server!", 18) == -1) {
            error("Write error");
        }

        // Close the connection
        close(new_sockfd);
    }

    return 0;
}