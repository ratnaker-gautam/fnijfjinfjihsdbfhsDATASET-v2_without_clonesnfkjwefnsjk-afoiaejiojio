//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <hostname> <from> <to>\n", argv[0]);
        return 1;
    }

    char *hostname = argv[1];
    char *from = argv[2];
    char *to = argv[3];

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, hostname, &server.sin_addr);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        return 1;
    }

    char buf[BUFSIZE];
    sprintf(buf, "HELO %s\r\n", hostname);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    sprintf(buf, "MAIL FROM: <%s>\r\n", from);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    sprintf(buf, "RCPT TO: <%s>\r\n", to);
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    sprintf(buf, "DATA\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    sprintf(buf, "Subject: Hello from C\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    sprintf(buf, "Hello from C!\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    sprintf(buf, ".\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    sprintf(buf, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("Message sent successfully!\n");

    return 0;
}