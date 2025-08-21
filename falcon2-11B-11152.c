//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Connect to the SMTP server
    int sockfd;
    struct sockaddr_in server_addr;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send the SMTP command to start the session
    int n = write(sockfd, "EHLO localhost\r\n", 13);
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email message
    char msg[100];
    printf("Enter your email message: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email address
    printf("Enter your email address: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email recipient
    printf("Enter the recipient's email address: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email subject
    printf("Enter the email subject: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email message
    printf("Enter your email message: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email sender's address
    printf("Enter the sender's email address: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email recipient's address
    printf("Enter the recipient's email address: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Send the email message
    printf("Enter your email message: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\r\n")] = '\0';
    n = write(sockfd, msg, strlen(msg));
    if (n < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}