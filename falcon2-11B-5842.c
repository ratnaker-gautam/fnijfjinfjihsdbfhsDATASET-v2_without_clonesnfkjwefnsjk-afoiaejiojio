//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

int main() {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    char buffer[256];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    // Bind the socket to port 1234
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    portno = htons(1234);
    clilen = sizeof(cli_addr);
    if ((clilen = sizeof(cli_addr)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connected to client\n");

    while (1) {
        // Receive data
        memset(buffer, 0, 256);
        clilen = sizeof(cli_addr);
        if (recvfrom(sockfd, buffer, 256, 0, (struct sockaddr *)&cli_addr, &clilen) == -1) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }

        printf("%s\n", buffer);

        // Send data back
        memset(buffer, 0, 256);
        snprintf(buffer, 256, "Message from server: %s\n", "Hello, World!");
        if (sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *)&cli_addr, clilen) == -1) {
            perror("sendto");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}