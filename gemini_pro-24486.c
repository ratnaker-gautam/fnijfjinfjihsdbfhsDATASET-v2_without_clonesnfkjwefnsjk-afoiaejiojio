//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    // Create a UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Loop to listen for incoming messages
    while (1) {
        // Clear the buffer
        memset(buffer, 0, sizeof(buffer));

        // Receive a message from the client
        clilen = sizeof(cli_addr);
        if (recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &cli_addr, &clilen) < 0) {
            perror("ERROR on recvfrom");
            continue;
        }

        // Print the message from the client
        printf("Message from client: %s\n", buffer);

        // Send a message back to the client
        if (sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *) &cli_addr, clilen) < 0) {
            perror("ERROR on sendto");
            continue;
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}