//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CONNECTIONS 5
#define MAX_MESSAGE_LEN 100

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Fill in the server address information
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    // Create a buffer for incoming messages
    char buffer[MAX_MESSAGE_LEN];

    // Accept incoming connections
    while (1) {
        int client_sockfd = accept(sockfd, NULL, NULL);
        if (client_sockfd < 0) {
            perror("Error accepting connection");
            return 1;
        }

        // Read message from client
        int n = read(client_sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("Error reading from client");
            close(client_sockfd);
            continue;
        }
        buffer[n] = '\0';

        // Print received message
        printf("%s\n", buffer);

        // Send message to client
        write(client_sockfd, "You said: ", 10);
        write(client_sockfd, buffer, strlen(buffer));
        write(client_sockfd, "\n", 1);

        // Close connection
        close(client_sockfd);
    }

    return 0;
}