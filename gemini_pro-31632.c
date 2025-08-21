//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: automated
#include <stdlib.h>
#include <stdio.h>

#include <sys/types.h>
#include <sys/socket.h>

#include <netinet/in.h>

#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket.
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address.
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(143);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server.
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send a greeting to the server.
    if (send(sockfd, "HELO\r\n", 6, 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive a response from the server.
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response from the server.
    printf("%s", buffer);

    // Close the socket.
    close(sockfd);

    return 0;
}