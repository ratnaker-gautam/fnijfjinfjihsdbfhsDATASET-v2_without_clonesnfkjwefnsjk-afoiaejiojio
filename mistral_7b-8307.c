//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: romantic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, new_sockfd, client_sockfd;
    struct sockaddr_in server, client;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];
    int read_size;

    // Initialize the server socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Configure the server socket
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    listen(sockfd, 3);

    // Print a romantic message to the console
    printf("Listening for love letters on port %d...\n", PORT);

    while (1) {
        clilen = sizeof(client);

        // Accept an incoming connection
        if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client, &clilen)) < 0) {
            error("accept failed");
        }

        // Read the love letter from the client
        read_size = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
        if (read_size < 0) {
            error("recv failed");
        }

        // Print a romantic message to the console
        printf("Received a love letter from %s:%d:\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));
        printf("%s\n", buffer);

        // Send a loving response back to the client
        const char *response = "Your love letter was received with great joy. I am yours forever.";
        send(new_sockfd, response, strlen(response), 0);

        // Close the connection
        close(new_sockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}