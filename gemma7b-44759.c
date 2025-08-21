//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main() {

    int sockfd, newsockfd, port, client_len;
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        client_len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Send a welcome message to the client
        char welcome_message[] = "Welcome to the server!";
        send(newsockfd, welcome_message, strlen(welcome_message), 0);

        // Receive the client's port number
        int client_port = recv(newsockfd, (char *)&client_port, sizeof(int), 0);
        if (client_port < 0) {
            perror("Error receiving client port number");
            close(newsockfd);
            continue;
        }

        // Broadcast the client's port number to other clients
        char broadcast_message[BUFFER_SIZE];
        sprintf(broadcast_message, "Client %d has joined the game.", client_port);
        sendto(sockfd, broadcast_message, strlen(broadcast_message), 0, (struct sockaddr *)&client_addr, client_len);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}