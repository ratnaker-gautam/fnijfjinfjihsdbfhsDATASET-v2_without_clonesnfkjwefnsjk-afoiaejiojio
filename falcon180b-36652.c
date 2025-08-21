//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define SERVER "localhost"
#define PORT 25
#define BUF_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUF_SIZE];
    char recv_buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send HELO command
    sprintf(send_buffer, "HELO client\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Send MAIL FROM command
    sprintf(send_buffer, "MAIL FROM: sender@example.com\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Send RCPT TO command
    sprintf(send_buffer, "RCPT TO: recipient@example.com\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Send DATA command
    sprintf(send_buffer, "DATA\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Send message body
    sprintf(send_buffer, "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Receive server response
    memset(recv_buffer, 0, BUF_SIZE);
    n = recv(sockfd, recv_buffer, BUF_SIZE, 0);
    printf("Server response: %s", recv_buffer);

    // Close socket
    close(sockfd);
    return 0;
}