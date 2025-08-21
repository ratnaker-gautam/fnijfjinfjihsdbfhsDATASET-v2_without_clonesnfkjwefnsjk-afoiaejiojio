//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 587

int main(int argc, char** argv) {
    if (argc < 4) {
        printf("Usage: %s <Romeo's IP> <Juliet's IP> <Message>\n", argv[0]);
        return 1;
    }

    int romeo_sock, juliet_sock;
    struct sockaddr_in romeo_addr, juliet_addr;

    romeo_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (romeo_sock < 0) {
        perror("socket");
        return 1;
    }

    juliet_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (juliet_sock < 0) {
        perror("socket");
        return 1;
    }

    romeo_addr.sin_family = AF_INET;
    romeo_addr.sin_port = htons(PORT);
    romeo_addr.sin_addr.s_addr = inet_addr(argv[1]);

    juliet_addr.sin_family = AF_INET;
    juliet_addr.sin_port = htons(PORT);
    juliet_addr.sin_addr.s_addr = inet_addr(argv[2]);

    int r = connect(romeo_sock, (struct sockaddr *) &romeo_addr, sizeof(romeo_addr));
    if (r < 0) {
        perror("connect");
        return 1;
    }

    r = connect(juliet_sock, (struct sockaddr *) &juliet_addr, sizeof(juliet_addr));
    if (r < 0) {
        perror("connect");
        return 1;
    }

    char buf[1024];

    // Romeo's letter
    strcpy(buf, "EHLO Romeo\r\n");
    send(romeo_sock, buf, strlen(buf), 0);
    recv(romeo_sock, buf, 1024, 0);

    strcpy(buf, "MAIL FROM: romeo@example.com\r\n");
    send(romeo_sock, buf, strlen(buf), 0);
    recv(romeo_sock, buf, 1024, 0);

    strcpy(buf, "RCPT TO: juliet@example.com\r\n");
    send(juliet_sock, buf, strlen(buf), 0);
    recv(juliet_sock, buf, 1024, 0);

    strcpy(buf, "DATA\r\n");
    send(romeo_sock, buf, strlen(buf), 0);
    recv(romeo_sock, buf, 1024, 0);

    strcpy(buf, argv[3]);
    strcat(buf, "\r\n.\r\n");
    send(romeo_sock, buf, strlen(buf), 0);
    recv(romeo_sock, buf, 1024, 0);

    strcpy(buf, "QUIT\r\n");
    send(romeo_sock, buf, strlen(buf), 0);
    recv(romeo_sock, buf, 1024, 0);

    // Juliet's reply
    strcpy(buf, "EHLO Juliet\r\n");
    send(juliet_sock, buf, strlen(buf), 0);
    recv(juliet_sock, buf, 1024, 0);

    strcpy(buf, "MAIL FROM: juliet@example.com\r\n");
    send(juliet_sock, buf, strlen(buf), 0);
    recv(juliet_sock, buf, 1024, 0);

    strcpy(buf, "RCPT TO: romeo@example.com\r\n");
    send(romeo_sock, buf, strlen(buf), 0);
    recv(romeo_sock, buf, 1024, 0);

    strcpy(buf, "DATA\r\n");
    send(juliet_sock, buf, strlen(buf), 0);
    recv(juliet_sock, buf, 1024, 0);

    strcpy(buf, "My dearest Romeo,\r\n");
    strcat(buf, argv[3]);
    strcat(buf, "\r\n.\r\n");
    send(juliet_sock, buf, strlen(buf), 0);
    recv(juliet_sock, buf, 1024, 0);

    strcpy(buf, "QUIT\r\n");
    send(juliet_sock, buf, strlen(buf), 0);
    recv(juliet_sock, buf, 1024, 0);

    close(romeo_sock);
    close(juliet_sock);

    return 0;
}