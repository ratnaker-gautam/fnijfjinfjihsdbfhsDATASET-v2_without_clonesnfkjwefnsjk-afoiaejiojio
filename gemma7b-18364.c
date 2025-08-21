//Gemma-7B DATASET v1.0 Category: Building a HTTP Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define SERVER_HOST "localhost"
#define SERVER_PORT 8080
#define REQUEST_PATH "/hello"

int main() {
    int sockfd, newsockfd, port, n;
    char buffer[1024];
    struct sockaddr_in server_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_HOST);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send request
    char request[1024] = "GET "REQUEST_PATH"\r\n";
    n = write(sockfd, request, strlen(request));
    if (n < 0) {
        perror("Error sending request");
        exit(1);
    }

    // Receive response
    n = read(sockfd, buffer, 1024);
    if (n < 0) {
        perror("Error receiving response");
        exit(1);
    }

    // Print response
    printf("%s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}