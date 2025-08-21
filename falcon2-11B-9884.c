//Falcon2-11B DATASET v1.0 Category: Networking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[256];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        return 1;
    }

    // Set up the server address structure
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("ERROR on binding");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("ERROR on listening");
        return 1;
    }

    printf("Listening on port %d...\n", PORT);

    // Accept a connection
    if ((n = accept(sockfd, NULL, NULL)) == -1) {
        perror("ERROR on accepting");
        return 1;
    }

    printf("Connection accepted from %s\n", inet_ntoa(servaddr.sin_addr));

    // Receive data from the client
    if ((n = recv(sockfd, buffer, 256, 0)) == -1) {
        perror("ERROR receiving data");
        return 1;
    }

    printf("Received data: %s\n", buffer);

    // Send data back to the client
    strcpy(buffer, "Hello, client!");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("ERROR sending data");
        return 1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}