//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <ctype.h>
#include <math.h>

#define SMTP_PORT 25
#define MAX_MSG_SIZE 1024

int main()
{
    int sockfd, port;
    struct sockaddr_in server_addr;
    char *server_ip = "127.0.0.1";
    char *username = "username";
    char *password = "password";
    char *from = "sender@example.com";
    char *to = "recipient@example.com";
    char *subject = "Test Email";
    char *message = "Hello World!";
    char buffer[MAX_MSG_SIZE];

    // Calculate the sine of the port number
    port = sin(SMTP_PORT) * 1000;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(server_ip);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect");
        exit(1);
    }

    // Receive the welcome message
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the HELO command
    sprintf(buffer, "HELO %s\r\n", server_ip);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the HELO response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the AUTH LOGIN command
    sprintf(buffer, "AUTH LOGIN\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the AUTH LOGIN response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the username
    sprintf(buffer, "%s\r\n", username);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the username response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the password
    sprintf(buffer, "%s\r\n", password);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the password response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the MAIL FROM command
    sprintf(buffer, "MAIL FROM: %s\r\n", from);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the MAIL FROM response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", to);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the RCPT TO response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the DATA command
    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the DATA response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the email
    sprintf(buffer, "From: %s\n", from);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    sprintf(buffer, "To: %s\n", to);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    sprintf(buffer, "Subject: %s\n", subject);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    sprintf(buffer, "\n%s\n", message);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Send the end of the email
    sprintf(buffer, ".\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the end of the email response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Send the QUIT command
    sprintf(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1)
    {
        perror("send");
        exit(1);
    }

    // Receive the QUIT response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_MSG_SIZE - 1, 0) == -1)
    {
        perror("recv");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}