//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT 8080
#define MAX_LINE 1024

int main() {
    int sockfd;
    char buffer[MAX_LINE];
    struct sockaddr_in servaddr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    while (1) {
        // Get input from the user
        printf("Enter a message: ");
        fgets(buffer, MAX_LINE, stdin);

        // Send the message to the server
        if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
            perror("send");
            exit(1);
        }

        // Receive a response from the server
        if (recv(sockfd, buffer, MAX_LINE, 0) < 0) {
            perror("recv");
            exit(1);
        }

        // Print the response to the user
        printf("Received: %s", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}