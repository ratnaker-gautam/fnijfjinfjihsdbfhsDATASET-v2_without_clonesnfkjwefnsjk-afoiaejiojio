//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Custom error handling macro
#define CHECK_ERROR(expr, msg)                                         \
    do {                                                              \
        if ((expr) == -1) {                                          \
            perror(msg);                                              \
            exit(EXIT_FAILURE);                                       \
        }                                                             \
    } while (0)

int main()
{
    // Create a socket for TCP communication
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    CHECK_ERROR(sockfd, "socket");

    // Configure the server address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    CHECK_ERROR(inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr), "inet_pton");

    // Connect to the server
    CHECK_ERROR(connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)), "connect");

    // Send a message to the server
    char *message = "Hello, world!";
    CHECK_ERROR(send(sockfd, message, strlen(message), 0), "send");

    // Receive a response from the server
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    CHECK_ERROR(recv(sockfd, buffer, sizeof(buffer), 0), "recv");

    // Print the server's response
    printf("Received from server: %s\n", buffer);

    // Close the socket connection
    CHECK_ERROR(close(sockfd), "close");

    return EXIT_SUCCESS;
}