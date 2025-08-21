//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SMTP_PORT 25

struct email {
    char *from;
    char *to;
    char *subject;
    char *body;
};

int send_email(struct email email) {
    int sockfd, n;
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SMTP_PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the HELO command
    n = write(sockfd, "HELO localhost\r\n", strlen("HELO localhost\r\n"));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    char buffer[1024];
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Check the server's response
    if (strncmp(buffer, "250", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the MAIL FROM command
    char mail_from[256];
    sprintf(mail_from, "MAIL FROM: <%s>\r\n", email.from);
    n = write(sockfd, mail_from, strlen(mail_from));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Check the server's response
    if (strncmp(buffer, "250", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the RCPT TO command
    char rcpt_to[256];
    sprintf(rcpt_to, "RCPT TO: <%s>\r\n", email.to);
    n = write(sockfd, rcpt_to, strlen(rcpt_to));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Check the server's response
    if (strncmp(buffer, "250", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the DATA command
    n = write(sockfd, "DATA\r\n", strlen("DATA\r\n"));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Check the server's response
    if (strncmp(buffer, "354", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the email body
    char body[1024];
    sprintf(body, "From: %s\nTo: %s\nSubject: %s\n\n%s\r\n.\r\n", email.from, email.to, email.subject, email.body);
    n = write(sockfd, body, strlen(body));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the server's response
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Check the server's response
    if (strncmp(buffer, "250", 3) != 0) {
        printf("Error: %s\n", buffer);
        return EXIT_FAILURE;
    }

    // Send the QUIT command
    n = write(sockfd, "QUIT\r\n", strlen("QUIT\r\n"));
    if (n < 0) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s from to subject body\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct email email;
    email.from = argv[1];
    email.to = argv[2];
    email.subject = argv[3];
    email.body = argv[4];

    return send_email(email);
}