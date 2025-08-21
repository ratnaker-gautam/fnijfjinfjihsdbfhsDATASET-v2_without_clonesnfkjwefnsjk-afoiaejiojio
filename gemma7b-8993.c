//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT_NUM 8080

int main() {

    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUM));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT_NUM);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 1);

    // Accept a connection
    struct sockaddr_in clientaddr;
    int clientlen = sizeof(clientaddr);
    sockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);

    // Send and receive data
    while (1) {
        // Receive data
        int numbytes = recv(sockfd, buffer, 1024, 0);
        if (numbytes < 0) {
            perror("Error receiving data");
            break;
        }

        // Send data
        numbytes = send(sockfd, buffer, numbytes, 0);
        if (numbytes < 0) {
            perror("Error sending data");
            break;
        }

        // Check if the client has disconnected
        if (numbytes == 0) {
            break;
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}