//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define IMAP_PORT 143

int main(int argc, char **argv)
{
    int sockfd;
    struct sockaddr_in servaddr;

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0)
    {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the login command
    char buf[1024];
    snprintf(buf, sizeof(buf), "LOGIN %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if (recv(sockfd, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Check the response code
    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "Login failed: %s", buf);
        exit(EXIT_FAILURE);
    }

    // Send the list command
    snprintf(buf, sizeof(buf), "LIST \"\"\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    while (recv(sockfd, buf, sizeof(buf), 0) > 0)
    {
        // Check if the response code is a continuation code
        if (strncmp(buf, "+", 1) == 0)
        {
            continue;
        }

        // Check if the response code is an error code
        if (strncmp(buf, "-", 1) == 0)
        {
            fprintf(stderr, "List failed: %s", buf);
            exit(EXIT_FAILURE);
        }

        // Otherwise, the response is a list of mailboxes
        printf("Mailbox: %s\n", buf);
    }

    // Send the logout command
    snprintf(buf, sizeof(buf), "LOGOUT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}