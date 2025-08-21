//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define BUF_SIZE 1024

void send_email(int sock) {
    char buf[BUF_SIZE];
    sprintf(buf, "HELO %s\r\n", "localhost");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "MAIL FROM: <sender@example.com>\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "RCPT TO: <recipient@example.com>\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "DATA\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "Subject: Test Email\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, "Hello World!\r\n");
    send(sock, buf, strlen(buf), 0);

    sprintf(buf, ".\r\n");
    send(sock, buf, strlen(buf), 0);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("localhost");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    send_email(sock);

    close(sock);

    return 0;
}