//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: lively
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
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Connect to server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send HELO command
    printf("Sending HELO command...\n");
    sprintf(buf, "HELO example.com\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Send MAIL FROM command
    printf("Sending MAIL FROM command...\n");
    sprintf(buf, "MAIL FROM:<your_email@example.com>\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Send RCPT TO command
    printf("Sending RCPT TO command...\n");
    sprintf(buf, "RCPT TO:<recipient_email@example.com>\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Send DATA command
    printf("Sending DATA command...\n");
    sprintf(buf, "DATA\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Send mail body
    printf("Sending mail body...\n");
    strcpy(buf, "From: your_email@example.com\r\nTo: recipient_email@example.com\r\nSubject: Test Email\r\n\r\nThis is a test email.\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Send QUIT command
    printf("Sending QUIT command...\n");
    sprintf(buf, "QUIT\r\n");
    send(sockfd, buf, strlen(buf), 0);

    // Close the socket
    printf("Closing socket...\n");
    close(sockfd);

    return 0;
}