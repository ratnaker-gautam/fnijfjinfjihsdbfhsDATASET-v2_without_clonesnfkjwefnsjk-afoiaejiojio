//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main() {
    int sockfd, newsockfd, clientlen, serveraddrlen, ping_status;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serveraddrlen = sizeof(server_addr);
    if (bind(sockfd, (struct sockaddr *)&server_addr, serveraddrlen) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *)&clientlen);
    if (newsockfd < 0) {
        perror("Error accepting client");
        exit(1);
    }

    // Send a ping message to the client
    sprintf(buffer, "Ping!");
    send(newsockfd, buffer, strlen(buffer), 0);

    // Receive the client's ping response
    recv(newsockfd, buffer, 1024, 0);

    // Check if the client's ping response is a success
    ping_status = strcmp(buffer, "Pong!");
    if (ping_status == 0) {
        printf("Client is online.\n");
    } else {
        printf("Client is offline.\n");
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}