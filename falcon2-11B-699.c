//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {

    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr;

    char buffer[256];

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Fill in the address of the server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Set up the socket to connect to the server
    if (connect(sockfd, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Receive message from the server
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("ERROR receiving");
        exit(1);
    }

    // Print the message
    printf("%s", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}