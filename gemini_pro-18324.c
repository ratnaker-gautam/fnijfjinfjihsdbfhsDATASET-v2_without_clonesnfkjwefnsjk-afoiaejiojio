//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a request to the server
    char *request = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
    int n = send(sockfd, request, strlen(request), 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    char buffer[1024];
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the response
    printf("%s", buffer);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}