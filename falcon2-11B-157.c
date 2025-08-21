//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SERVER_IP "smtp.gmail.com"
#define SERVER_PORT 25

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server\n");

    // Send HELO command
    sprintf(buffer, "HELO client\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<sender@example.com>\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<recipient@example.com>\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send message
    sprintf(buffer, "Subject: Test Email\r\n\r\nThis is a test email.\r\n.\r\n");
    write(sockfd, buffer, strlen(buffer));

    // Send QUIT command
    sprintf(buffer, "QUIT\r\n");
    write(sockfd, buffer, strlen(buffer));

    close(sockfd);

    return 0;
}