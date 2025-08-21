//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080

int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Prepare socket address
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept incoming connection
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        int clientfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (clientfd < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        // Receive message from client
        char buffer[256];
        int bytes_recv = recv(clientfd, buffer, sizeof(buffer), 0);
        if (bytes_recv <= 0) {
            perror("ERROR receiving message");
            exit(EXIT_FAILURE);
        }

        // Process message
        printf("Received message: %s\n", buffer);

        // Send reply to client
        char reply[256];
        sprintf(reply, "Message received: %s", buffer);
        int bytes_sent = send(clientfd, reply, sizeof(reply), 0);
        if (bytes_sent <= 0) {
            perror("ERROR sending reply");
            exit(EXIT_FAILURE);
        }

        // Close client connection
        close(clientfd);
    }

    close(sockfd);
    return 0;
}