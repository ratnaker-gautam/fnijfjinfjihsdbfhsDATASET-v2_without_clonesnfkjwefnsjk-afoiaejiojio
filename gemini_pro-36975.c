//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char *argv[])
{
    int sockfd;
    struct sockaddr_in server_addr;

    if (argc < 4) {
        fprintf(stderr, "Usage: %s <server-ip> <sender-email> <recipient-email>\n", argv[0]);
        return EXIT_FAILURE;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    int bytes_received;

    // Receive welcome message
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "220", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 220 welcome message\n");
        return EXIT_FAILURE;
    }

    // Send HELO command
    sprintf(buffer, "HELO localhost\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive HELO response
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "250", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 250 HELO response\n");
        return EXIT_FAILURE;
    }

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM: <%s>\r\n", argv[2]);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive MAIL FROM response
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "250", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 250 MAIL FROM response\n");
        return EXIT_FAILURE;
    }

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", argv[3]);
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive RCPT TO response
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "250", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 250 RCPT TO response\n");
        return EXIT_FAILURE;
    }

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive DATA response
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "354", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 354 DATA response\n");
        return EXIT_FAILURE;
    }

    // Send email message
    char message[1024];
    sprintf(message, "From: %s\r\n", argv[2]);
    sprintf(message, "%sTo: %s\r\n", message, argv[3]);
    sprintf(message, "%sSubject: Test Email\r\n", message);
    sprintf(message, "%s\r\n", message);
    sprintf(message, "%sThis is a test email.\r\n", message);

    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Send end of message
    sprintf(buffer, ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive end of message response
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "250", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 250 end of message response\n");
        return EXIT_FAILURE;
    }

    // Send QUIT command
    sprintf(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive QUIT response
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    if (strncmp(buffer, "221", 3) != 0) {
        fprintf(stderr, "Server did not respond with a 221 QUIT response\n");
        return EXIT_FAILURE;
    }

    close(sockfd);

    return EXIT_SUCCESS;
}