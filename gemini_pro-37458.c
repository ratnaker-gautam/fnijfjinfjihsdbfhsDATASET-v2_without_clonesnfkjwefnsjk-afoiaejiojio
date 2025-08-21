//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143

int main()
{
    // Declare the socket
    int sockfd;
    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    // Initialize the socket address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMAP_PORT);
    // Convert the IP address to binary format
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0)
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
    // Receive the welcome message
    char buffer[1024];
    int n;
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);
    // Send the login command
    const char *login_command = "LOGIN username password\r\n";
    n = send(sockfd, login_command, strlen(login_command), 0);
    if (n < 0)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }
    // Receive the login response
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);
    // Send the list command
    const char *list_command = "LIST \"\"\r\n";
    n = send(sockfd, list_command, strlen(list_command), 0);
    if (n < 0)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }
    // Receive the list response
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);
    // Send the logout command
    const char *logout_command = "LOGOUT\r\n";
    n = send(sockfd, logout_command, strlen(logout_command), 0);
    if (n < 0)
    {
        perror("send");
        exit(EXIT_FAILURE);
    }
    // Receive the logout response
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0)
    {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", buffer);
    // Close the socket
    close(sockfd);
    return 0;
}