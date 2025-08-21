//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: careful
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_NUM 8080

int main() {

    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUM));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(PORT_NUM);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        return 1;
    }

    // Send a message to the client
    snprintf(buffer, 1024, "Hello, world!");
    write(newsockfd, buffer, strlen(buffer) + 1);

    // Receive a message from the client
    read(newsockfd, buffer, 1024);
    printf("Client: %s\n", buffer);

    // Close the connection
    close(newsockfd);

    return 0;
}