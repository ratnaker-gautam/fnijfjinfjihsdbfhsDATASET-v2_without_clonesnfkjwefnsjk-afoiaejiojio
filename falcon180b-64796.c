//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER_ADDR "127.0.0.1"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buf[MAX_LINE];
    char recv_buf[MAX_LINE];
    int len;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    server_addr.sin_port = htons(SERVER_PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to connect to server\n");
        return 1;
    }

    // Send HELO command
    sprintf(send_buf, "HELO localhost\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send MAIL FROM command
    sprintf(send_buf, "MAIL FROM: <test@example.com>\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send RCPT TO command
    sprintf(send_buf, "RCPT TO: <user@example.com>\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send DATA command
    sprintf(send_buf, "DATA\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send message body
    sprintf(send_buf, "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send QUIT command
    sprintf(send_buf, "QUIT\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Receive server response
    memset(recv_buf, 0, MAX_LINE);
    len = recv(sockfd, recv_buf, MAX_LINE, 0);
    printf("Server response: %s", recv_buf);

    // Close socket
    close(sockfd);

    return 0;
}