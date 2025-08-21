//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set up server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // send HELO command
    strcpy(send_buffer, "HELO client\r\n");
    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n < 0) {
        printf("Error sending HELO command\n");
        exit(1);
    }

    // send MAIL FROM command
    strcpy(send_buffer, "MAIL FROM: client@example.com\r\n");
    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n < 0) {
        printf("Error sending MAIL FROM command\n");
        exit(1);
    }

    // send RCPT TO command
    strcpy(send_buffer, "RCPT TO: recipient@example.com\r\n");
    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n < 0) {
        printf("Error sending RCPT TO command\n");
        exit(1);
    }

    // send DATA command
    strcpy(send_buffer, "DATA\r\n");
    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n < 0) {
        printf("Error sending DATA command\n");
        exit(1);
    }

    // send message body
    strcpy(send_buffer, "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n");
    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n < 0) {
        printf("Error sending message body\n");
        exit(1);
    }

    // receive server response
    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Error receiving server response\n");
        exit(1);
    }

    // close socket
    close(sockfd);

    return 0;
}