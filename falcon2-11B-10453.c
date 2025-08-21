//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char host[] = "smtp.example.com";
    char message[] = "Subject: Visionary SMTP Client\r\n\r\nHello, World!";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25); // Standard SMTP port
    serv_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server.\n");

    // Send HELO command
    sprintf(buffer, "HELO %s\r\n", host);
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("Error sending HELO command");
        exit(EXIT_FAILURE);
    }

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO: %s\r\n", "user@example.com");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("Error sending RCPT TO command");
        exit(EXIT_FAILURE);
    }

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("Error sending DATA command");
        exit(EXIT_FAILURE);
    }

    // Send email content
    sprintf(buffer, "%s\r\n", message);
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("Error sending email content");
        exit(EXIT_FAILURE);
    }

    // Send QUIT command
    sprintf(buffer, "QUIT\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("Error sending QUIT command");
        exit(EXIT_FAILURE);
    }

    close(sockfd);
    return 0;
}