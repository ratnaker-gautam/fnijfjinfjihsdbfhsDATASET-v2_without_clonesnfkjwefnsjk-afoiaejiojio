//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUF 1024
#define SERVER_PORT 25

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char send_buf[MAX_BUF], recv_buf[MAX_BUF];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    strcpy(server_addr.sin_zero, "");
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send HELO command
    sprintf(send_buf, "HELO localhost\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send MAIL FROM command
    sprintf(send_buf, "MAIL FROM: <sender@example.com>\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send RCPT TO command
    sprintf(send_buf, "RCPT TO: <recipient@example.com>\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send DATA command
    sprintf(send_buf, "DATA\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send message body
    sprintf(send_buf, "Subject: Test Message\r\n\r\nHello, world!\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Send QUIT command
    sprintf(send_buf, "QUIT\r\n");
    send(sockfd, send_buf, strlen(send_buf), 0);

    // Receive response
    n = recv(sockfd, recv_buf, MAX_BUF, 0);
    if (n < 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    // Print response
    printf("Response:\n%s", recv_buf);

    // Close socket
    close(sockfd);

    return 0;
}