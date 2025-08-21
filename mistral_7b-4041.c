//MISTRAL-7B DATASET v1.0 Category: Building a SMTP Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 4096

int main(int argc, char **argv) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // EHLO command
    char ehlo[] = "HELO localhost\r\n";
    send(sockfd, ehlo, strlen(ehlo), 0);

    // Mail from command
    char from[] = "FROM: <sender@example.com>\r\n";
    send(sockfd, from, strlen(from), 0);

    // Rcpt to command
    char to[] = "RCPT TO: <recipient@example.com>\r\n";
    send(sockfd, to, strlen(to), 0);

    // Data command
    char data[] = "DATA\r\n";
    send(sockfd, data, strlen(data), 0);

    // Message body
    char message[] = "Subject: Test SMTP Client\r\n\r\nThis is a test message for SMTP Client.\r\n.";
    send(sockfd, message, strlen(message), 0);

    // Quit command
    char quit[] = "QUIT\r\n";
    send(sockfd, quit, strlen(quit), 0);

    close(sockfd);

    return EXIT_SUCCESS;
}