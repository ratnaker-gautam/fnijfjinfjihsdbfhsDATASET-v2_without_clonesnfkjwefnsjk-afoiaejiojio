//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: secure
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char *from = "sender@example.com";
    char *to = "receiver@example.com";
    char *message = "This is a test email.";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the address struct
    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        exit(1);
    }

    // Send the SMTP commands
    n = sprintf(buffer, "HELO localhost\r\n");
    if (write(sockfd, buffer, n) < 0) {
        perror("Error sending HELO command");
        exit(1);
    }

    n = sprintf(buffer, "MAIL FROM:<%s>\r\n", from);
    if (write(sockfd, buffer, n) < 0) {
        perror("Error sending MAIL FROM command");
        exit(1);
    }

    n = sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    if (write(sockfd, buffer, n) < 0) {
        perror("Error sending RCPT TO command");
        exit(1);
    }

    n = sprintf(buffer, "DATA\r\n");
    if (write(sockfd, buffer, n) < 0) {
        perror("Error sending DATA command");
        exit(1);
    }

    // Send the message
    n = sprintf(buffer, "From: %s\r\nTo: %s\r\nSubject: Test\r\n\r\n%s", from, to, message);
    if (write(sockfd, buffer, n) < 0) {
        perror("Error sending message");
        exit(1);
    }

    // End the message
    n = sprintf(buffer, ".\r\n");
    if (write(sockfd, buffer, n) < 0) {
        perror("Error ending message");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}