//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SMTP_PORT 25

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <server> <sender> <recipient>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server = argv[1];
    char *sender = argv[2];
    char *recipient = argv[3];

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buf[1024];

    // Receive the server's welcome message
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the HELO command
    sprintf(buf, "HELO %s\r\n", server);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response to the HELO command
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: <%s>\r\n", sender);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response to the MAIL FROM command
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: <%s>\r\n", recipient);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response to the RCPT TO command
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the DATA command
    if (send(sock, "DATA\r\n", 5, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response to the DATA command
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the email message
    sprintf(buf, "From: %s\r\n", sender);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    sprintf(buf, "To: %s\r\n", recipient);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    sprintf(buf, "Subject: Test email\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    sprintf(buf, "This is a test email.\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Send the end of the message
    if (send(sock, ".\r\n", 2, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response to the message
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send the QUIT command
    if (send(sock, "QUIT\r\n", 5, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server's response to the QUIT command
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    close(sock);

    return EXIT_SUCCESS;
}