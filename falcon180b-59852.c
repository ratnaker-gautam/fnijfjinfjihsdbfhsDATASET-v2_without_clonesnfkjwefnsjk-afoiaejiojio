//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 25
#define HOST "smtp.example.com"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send HELO command
    char helo_cmd[100] = "HELO example.com\r\n";
    send(sockfd, helo_cmd, strlen(helo_cmd), 0);

    // Send MAIL FROM command
    char mail_from_cmd[200] = "MAIL FROM:<sender@example.com>\r\n";
    send(sockfd, mail_from_cmd, strlen(mail_from_cmd), 0);

    // Send RCPT TO command
    char rcpt_to_cmd[200] = "RCPT TO:<recipient@example.com>\r\n";
    send(sockfd, rcpt_to_cmd, strlen(rcpt_to_cmd), 0);

    // Send DATA command
    char data_cmd[50] = "DATA\r\n";
    send(sockfd, data_cmd, strlen(data_cmd), 0);

    // Send message body
    char message_body[200] = "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n";
    send(sockfd, message_body, strlen(message_body), 0);

    // Send QUIT command
    char quit_cmd[50] = "QUIT\r\n";
    send(sockfd, quit_cmd, strlen(quit_cmd), 0);

    // Close socket
    close(sockfd);

    return 0;
}