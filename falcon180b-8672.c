//Falcon-180B DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Initialize server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind to local address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is waiting for a connection...\n");

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
    if (newsockfd < 0) {
        printf("Error accepting connection\n");
        exit(1);
    }

    printf("Connection accepted\n");

    // Send data to client
    send(newsockfd, "You have connected to the server.\n", strlen("You have connected to the server.\n"), 0);

    // Receive data from client
    memset(buffer, 0, sizeof(buffer));
    recv(newsockfd, buffer, MAX, 0);
    printf("Client message: %s\n", buffer);

    // Close sockets
    close(sockfd);
    close(newsockfd);

    return 0;
}