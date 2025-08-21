//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Create address struct
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listening");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connection
    int clientfd = accept(sockfd, NULL, NULL);
    if (clientfd < 0) {
        perror("ERROR on accepting");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    char buffer[1024];
    int bytes_read = recv(clientfd, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("ERROR reading from socket");
        exit(EXIT_FAILURE);
    }

    // Print received message
    printf("Received message: %s\n", buffer);

    // Send response to client
    char response[1024];
    snprintf(response, sizeof(response), "Hello, client!");
    send(clientfd, response, strlen(response), 0);

    // Close socket
    close(clientfd);
    close(sockfd);

    return 0;
}