//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define MAX_SIZE 1024

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char *host = "mail.example.com";
    char *from = "sender@example.com";
    char *to = "recipient@example.com";
    char *subject = "Test email";
    char *body = "Hello, world!";
    char buffer[MAX_SIZE];

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Could not create socket");

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0)
        error("Invalid address");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Could not connect to server");

    // Read the greeting from the server
    if (recv(sockfd, buffer, MAX_SIZE, 0) < 0)
        error("Could not read greeting");
    printf("%s\n", buffer);

    // Send the HELO command
    sprintf(buffer, "HELO %s\r\n", host);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send HELO command");

    // Read the server's response
    if (recv(sockfd, buffer, MAX_SIZE, 0) < 0)
        error("Could not read server's response");
    printf("%s\n", buffer);

    // Send the MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send MAIL FROM command");

    // Read the server's response
    if (recv(sockfd, buffer, MAX_SIZE, 0) < 0)
        error("Could not read server's response");
    printf("%s\n", buffer);

    // Send the RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send RCPT TO command");

    // Read the server's response
    if (recv(sockfd, buffer, MAX_SIZE, 0) < 0)
        error("Could not read server's response");
    printf("%s\n", buffer);

    // Send the DATA command
    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send DATA command");

    // Read the server's response
    if (recv(sockfd, buffer, MAX_SIZE, 0) < 0)
        error("Could not read server's response");
    printf("%s\n", buffer);

    // Send the email header
    sprintf(buffer, "From: %s\r\n", from);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send email header");
    sprintf(buffer, "To: %s\r\n", to);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send email header");
    sprintf(buffer, "Subject: %s\r\n", subject);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send email header");

    // Send the email body
    sprintf(buffer, "\r\n%s\r\n", body);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send email body");

    // Send the dot to terminate the email
    sprintf(buffer, ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send dot");

    // Read the server's response
    if (recv(sockfd, buffer, MAX_SIZE, 0) < 0)
        error("Could not read server's response");
    printf("%s\n", buffer);

    // Send the QUIT command
    sprintf(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        error("Could not send QUIT command");

    // Close the socket
    close(sockfd);

    return 0;
}