//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 512

// Function to send email
void send_email(int sockfd, const char* recipient, const char* subject, const char* body) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "HELO localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "MAIL FROM: sender@localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "RCPT TO: %s\r\n", recipient);
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "Subject: %s\r\n", subject);
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "%s\r\n.\r\n", body);
    send(sockfd, buffer, strlen(buffer), 0);

    close(sockfd);
}

// Function to create socket
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(1);
    }
    return sockfd;
}

// Main function
int main() {
    char recipient[50] = "recipient@example.com";
    char subject[100] = "Test Email";
    char body[200] = "This is a test email sent using a SMTP client in C.";

    int sockfd = create_socket();

    send_email(sockfd, recipient, subject, body);

    return 0;
}