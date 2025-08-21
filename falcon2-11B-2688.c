//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/tcp.h>

#define PORT 80

int main() {
    struct sockaddr_in servaddr;
    int sockfd, n;
    struct hostent *host;
    char buffer[256];

    // Define the hostname or IP address of the server
    char hostname[] = "www.tinder.com";

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send the request
    n = write(sockfd, "GET / HTTP/1.1\r\n\r\n", 32);
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response
    bzero(buffer, sizeof(buffer));
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}