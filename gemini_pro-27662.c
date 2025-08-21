//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send a message to the server
    char *msg = "Hello, world!";
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Receive a message from the server
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Print the message from the server
    printf("Received from server: %s\n", buf);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}