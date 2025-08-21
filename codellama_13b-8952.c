//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define MAX_BUF_LEN 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server> <message>\n", argv[0]);
        return 1;
    }

    char *server = argv[1];
    char *message = argv[2];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);

    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    char buf[MAX_BUF_LEN];
    sprintf(buf, "HELO %s\r\n", server);
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "MAIL FROM: <sender@example.com>\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "RCPT TO: <recipient@example.com>\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "DATA\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "From: Sender <sender@example.com>\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "To: Recipient <recipient@example.com>\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "Subject: %s\r\n\r\n", message);
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, ".\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "QUIT\r\n");
    send(sock, buf, strlen(buf), 0);

    close(sock);
    return 0;
}