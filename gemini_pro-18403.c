//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define SMTP_BANNER "220"

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <smtp_server> <sender_email> <recipient_email>\n", argv[0]);
        return EXIT_FAILURE;
    }
    char *smtp_server = argv[1];
    char *sender_email = argv[2];
    char *recipient_email = argv[3];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Resolve the hostname
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the banner
    char banner[BUFSIZ];
    if (recv(sockfd, banner, sizeof(banner) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(banner, SMTP_BANNER, strlen(SMTP_BANNER)) != 0) {
        fprintf(stderr, "Invalid SMTP banner: %s\n", banner);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the HELO command
    char helo[BUFSIZ];
    snprintf(helo, sizeof(helo), "HELO %s\r\n", "localhost");
    if (send(sockfd, helo, strlen(helo), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response
    char response[BUFSIZ];
    if (recv(sockfd, response, sizeof(response) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(response, "250", 3) != 0) {
        fprintf(stderr, "Invalid HELO response: %s\n", response);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the MAIL FROM command
    char mail_from[BUFSIZ];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM: <%s>\r\n", sender_email);
    if (send(sockfd, mail_from, strlen(mail_from), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sockfd, response, sizeof(response) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(response, "250", 3) != 0) {
        fprintf(stderr, "Invalid MAIL FROM response: %s\n", response);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the RCPT TO command
    char rcpt_to[BUFSIZ];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO: <%s>\r\n", recipient_email);
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sockfd, response, sizeof(response) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(response, "250", 3) != 0) {
        fprintf(stderr, "Invalid RCPT TO response: %s\n", response);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the DATA command
    char data[BUFSIZ];
    snprintf(data, sizeof(data), "DATA\r\n");
    if (send(sockfd, data, strlen(data), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sockfd, response, sizeof(response) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(response, "354", 3) != 0) {
        fprintf(stderr, "Invalid DATA response: %s\n", response);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the email body
    char body[] = "Hello world!\n";
    if (send(sockfd, body, strlen(body), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the end of the email body
    char eob[] = "\r\n.\r\n";
    if (send(sockfd, eob, strlen(eob), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sockfd, response, sizeof(response) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(response, "250", 3) != 0) {
        fprintf(stderr, "Invalid DATA response: %s\n", response);
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Send the QUIT command
    char quit[] = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) == -1) {
        perror("send");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the response
    if (recv(sockfd, response, sizeof(response) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return EXIT_FAILURE;
    }
    if (strncmp(response, "221", 3) != 0) {
        fprintf(stderr, "Invalid QUIT response: %s\n", response);
        close(sockfd);
        return EXIT_FAILURE;
    }

    close(sockfd);
    return EXIT_SUCCESS;
}