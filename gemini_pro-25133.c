//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the SMTP server
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Read the greeting message
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the EHLO command
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "EHLO localhost\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response to the EHLO command
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the MAIL FROM command
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "MAIL FROM: <sender@example.com>\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response to the MAIL FROM command
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the RCPT TO command
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "RCPT TO: <recipient@example.com>\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response to the RCPT TO command
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the DATA command
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "DATA\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response to the DATA command
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the email body
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "From: sender@example.com\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    memset(buf, 0, sizeof(buf));
    sprintf(buf, "To: recipient@example.com\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    memset(buf, 0, sizeof(buf));
    sprintf(buf, "Subject: This is a test email\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    memset(buf, 0, sizeof(buf));
    sprintf(buf, "This is the body of the email.\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Send the end of the email body
    memset(buf, 0, sizeof(buf));
    sprintf(buf, ".\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response to the end of the email body
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the QUIT command
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Read the response to the QUIT command
    memset(buf, 0, sizeof(buf));
    if (recv(sock, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}