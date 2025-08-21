//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[1024];
    char hostname[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Get the hostname
    if (gethostname(hostname, sizeof(hostname)) == -1)
    {
        perror("gethostname");
        return EXIT_FAILURE;
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0)
    {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the welcome message
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the HELO command
    snprintf(buffer, sizeof(buffer), "HELO %s\r\n", hostname);
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the HELO response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the MAIL FROM command
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the MAIL FROM response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the RCPT TO command
    snprintf(buffer, sizeof(buffer), "RCPT TO: <recipient@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the RCPT TO response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the DATA command
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the DATA response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the email body
    snprintf(buffer, sizeof(buffer), "Subject: Test email\n\nThis is a test email.\n");
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Send the dot to terminate the email body
    snprintf(buffer, sizeof(buffer), ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the QUIT response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}