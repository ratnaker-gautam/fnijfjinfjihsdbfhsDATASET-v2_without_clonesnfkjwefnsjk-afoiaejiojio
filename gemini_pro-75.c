//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: %s <sender> <recipient> <subject>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the SMTP server
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Receive the welcome message
    char buf[1024];
    int n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the EHLO command
    sprintf(buf, "EHLO %s\r\n", "localhost");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response to the EHLO command
    n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: %s\r\n", argv[1]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response to the MAIL FROM command
    n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: %s\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response to the RCPT TO command
    n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the DATA command
    sprintf(buf, "DATA\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response to the DATA command
    n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the email message
    sprintf(buf, "From: %s\r\n", argv[1]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }
    sprintf(buf, "To: %s\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }
    sprintf(buf, "Subject: %s\r\n", argv[3]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }
    sprintf(buf, "\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }
    sprintf(buf, "This is the body of the email.\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Send the end of the email message
    sprintf(buf, ".\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response to the end of the email message
    n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response to the QUIT command
    n = recv(sock, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Close the socket
    close(sock);

    return 0;
}