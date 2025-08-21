//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFSIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send a request to the server
    char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n";
    if (send(sockfd, request, sizeof(request), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    char buf[BUFSIZE];
    int nbytes;
    while ((nbytes = recv(sockfd, buf, BUFSIZE, 0)) > 0) {
        if (write(STDOUT_FILENO, buf, nbytes) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Close the socket
    if (close(sockfd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}