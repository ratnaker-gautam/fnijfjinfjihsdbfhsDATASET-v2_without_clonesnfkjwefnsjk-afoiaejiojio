//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *message = "This is a test email. ";
    int message_len = strlen(message);
    char buffer[BUF_SIZE];
    char *ptr;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    // send HELO command
    send(sockfd, "HELO localhost\r\n", strlen("HELO localhost\r\n"), 0);

    // send MAIL FROM command
    send(sockfd, "MAIL FROM:<test@example.com>\r\n", strlen("MAIL FROM:<test@example.com>\r\n"), 0);

    // send RCPT TO command
    send(sockfd, "RCPT TO:<recipient@example.com>\r\n", strlen("RCPT TO:<recipient@example.com>\r\n"), 0);

    // send DATA command
    send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);

    // send message
    send(sockfd, message, message_len, 0);
    send(sockfd, ".\r\n", strlen(". \r\n"), 0);

    // receive response
    memset(buffer, 0, BUF_SIZE);
    if (recv(sockfd, buffer, BUF_SIZE, 0) == -1) {
        perror("recv");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // close socket
    close(sockfd);

    return 0;
}