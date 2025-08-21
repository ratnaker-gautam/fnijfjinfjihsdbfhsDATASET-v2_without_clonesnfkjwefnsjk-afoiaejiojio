//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return -1;
    }

    // Send the HELO command
    char *helo = "HELO localhost\r\n";
    if (send(sockfd, helo, strlen(helo), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the server response
    char buffer[1024];
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the server response
    printf("%s", buffer);

    // Send the MAIL FROM command
    char *mail_from = "MAIL FROM: <test@localhost>\r\n";
    if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the server response
    printf("%s", buffer);

    // Send the RCPT TO command
    char *rcpt_to = "RCPT TO: <test@localhost>\r\n";
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the server response
    printf("%s", buffer);

    // Send the DATA command
    char *data = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the server response
    printf("%s", buffer);

    // Send the email message
    char *message = "Subject: Test email\r\n\r\nThis is a test email.\r\n";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send");
        return -1;
    }

    // Send the end of the message
    char *end_of_message = ".\r\n";
    if (send(sockfd, end_of_message, strlen(end_of_message), 0) < 0) {
        perror("send");
        return -1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return -1;
    }

    // Print the server response
    printf("%s", buffer);

    // Send the QUIT command
    char *quit = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}