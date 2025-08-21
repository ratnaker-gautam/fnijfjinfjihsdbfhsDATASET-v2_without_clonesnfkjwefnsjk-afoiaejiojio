//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 143

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configure the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Receive the welcome message from the server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buffer);

    // Send the login command to the server
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "LOGIN \"username\" \"password\"\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buffer);

    // Send the select command to the server
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "SELECT \"inbox\"\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buffer);

    // Send the fetch command to the server
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "FETCH 1 BODY[TEXT]\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buffer);

    // Send the logout command to the server
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "LOGOUT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}