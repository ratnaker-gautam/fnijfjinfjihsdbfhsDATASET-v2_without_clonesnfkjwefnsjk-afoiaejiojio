//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFF_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buff[BUFF_SIZE];

    // Create a UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(8080);

    // Send a message to the server
    n = sendto(sockfd, "Hi Server", strlen("Hi Server"), 0, (struct sockaddr *) &servaddr, sizeof(servaddr));
    if (n < 0) {
        perror("sendto failed");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server
    n = recvfrom(sockfd, buff, BUFF_SIZE, 0, NULL, NULL);
    if (n < 0) {
        perror("recvfrom failed");
        exit(EXIT_FAILURE);
    }

    // Print the message received from the server
    printf("Received: %s\n", buff);

    // Close the socket
    close(sockfd);

    return 0;
}