//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_MAIL_SIZE 10240

int main() {
    struct sockaddr_in server_addr;
    int sockfd, bytes_received;
    char mail[MAX_MAIL_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send HELO command
    strcpy(mail, "HELO localhost\r\n");
    send(sockfd, mail, strlen(mail), 0);

    // Receive server response
    bytes_received = recv(sockfd, mail, MAX_MAIL_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", mail);

    // Send MAIL FROM command
    strcpy(mail, "MAIL FROM: <sender@example.com>\r\n");
    send(sockfd, mail, strlen(mail), 0);

    // Receive server response
    bytes_received = recv(sockfd, mail, MAX_MAIL_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", mail);

    // Send RCPT TO command
    strcpy(mail, "RCPT TO: <receiver@example.com>\r\n");
    send(sockfd, mail, strlen(mail), 0);

    // Receive server response
    bytes_received = recv(sockfd, mail, MAX_MAIL_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", mail);

    // Send DATA command
    strcpy(mail, "DATA\r\n");
    send(sockfd, mail, strlen(mail), 0);

    // Receive server response
    bytes_received = recv(sockfd, mail, MAX_MAIL_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", mail);

    // Send mail content
    strcpy(mail, "Subject: Test Email\r\n\r\nThis is a test email.\r\n.\r\n");
    send(sockfd, mail, strlen(mail), 0);

    // Send QUIT command
    strcpy(mail, "QUIT\r\n");
    send(sockfd, mail, strlen(mail), 0);

    // Receive server response
    bytes_received = recv(sockfd, mail, MAX_MAIL_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", mail);

    // Close the socket
    close(sockfd);

    return 0;
}