//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_MSG_LEN 1024
#define SMTP_PORT 25

// Function to send a message to the SMTP server
int send_message(int sockfd, char *message) {
    int len = strlen(message);

    // Send the message length
    if (send(sockfd, &len, sizeof(int), 0) == -1) {
        perror("send");
        return -1;
    }

    // Send the message
    if (send(sockfd, message, len, 0) == -1) {
        perror("send");
        return -1;
    }

    return 0;
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Connect to the SMTP server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(SMTP_PORT);
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return -1;
    }

    // Send the HELO command
    char helo[] = "HELO localhost\r\n";
    if (send_message(sockfd, helo) == -1) {
        return -1;
    }

    // Send the MAIL FROM command
    char mail_from[] = "MAIL FROM: <sender@example.com>\r\n";
    if (send_message(sockfd, mail_from) == -1) {
        return -1;
    }

    // Send the RCPT TO command
    char rcpt_to[] = "RCPT TO: <recipient@example.com>\r\n";
    if (send_message(sockfd, rcpt_to) == -1) {
        return -1;
    }

    // Send the DATA command
    char data[] = "DATA\r\n";
    if (send_message(sockfd, data) == -1) {
        return -1;
    }

    // Send the message body
    char message[] = "Hello world!\n";
    if (send_message(sockfd, message) == -1) {
        return -1;
    }

    // Send the CRLF.CRLF sequence to terminate the message
    char crlf[] = "\r\n.\r\n";
    if (send_message(sockfd, crlf) == -1) {
        return -1;
    }

    // Send the QUIT command
    char quit[] = "QUIT\r\n";
    if (send_message(sockfd, quit) == -1) {
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}