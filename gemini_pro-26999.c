//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Specify the server address
    portno = 25;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(portno);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a HELO command
    strcpy(buffer, "HELO mail.example.com\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending HELO command");
        exit(1);
    }

    // Receive the server response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Print the server response
    printf("%s", buffer);

    // Send a MAIL FROM command
    strcpy(buffer, "MAIL FROM:<sender@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending MAIL FROM command");
        exit(1);
    }

    // Receive the server response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Print the server response
    printf("%s", buffer);

    // Send a RCPT TO command
    strcpy(buffer, "RCPT TO:<recipient@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending RCPT TO command");
        exit(1);
    }

    // Receive the server response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Print the server response
    printf("%s", buffer);

    // Send a DATA command
    strcpy(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending DATA command");
        exit(1);
    }

    // Receive the server response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Print the server response
    printf("%s", buffer);

    // Send the email message
    strcpy(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending email message");
        exit(1);
    }

    // Receive the server response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving server response");
        exit(1);
    }

    // Print the server response
    printf("%s", buffer);

    // Send a QUIT command
    strcpy(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending QUIT command");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}