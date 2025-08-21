//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX 100

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_size;
    char buffer[MAX];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket");
        exit(1);
    }

    puts("Socket created");

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server address to socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket");
        exit(1);
    }

    puts("Socket bound to port 8080");

    // Start listening for client requests
    if (listen(sockfd, 3) < 0) {
        printf("Error listening");
        exit(1);
    }

    puts("Server is listening");

    // Accept a connection
    client_size = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_size);

    if (newsockfd < 0) {
        printf("Error accepting connection");
        exit(1);
    }

    puts("Connection accepted");

    // Send welcome message to client
    send(newsockfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

    // Receive data from client
    memset(buffer, 0, MAX);
    recv(newsockfd, buffer, MAX, 0);

    // Print received data
    printf("Received data: %s", buffer);

    // Close sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}