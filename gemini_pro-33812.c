//GEMINI-pro DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>

#define PORT 80
#define MAX_RESP 1024

int main() {
    struct sockaddr_in addr;
    int sockfd, resp_len;
    char request[1024], response[MAX_RESP];

    // Create a socket.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Set up the address.
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server.
    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    // Send a request.
    strcpy(request, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n");
    send(sockfd, request, strlen(request), 0);

    // Receive a response.
    resp_len = recv(sockfd, response, MAX_RESP, 0);
    if (resp_len == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Print the response.
    printf("%s", response);

    // Close the socket.
    close(sockfd);

    return 0;
}