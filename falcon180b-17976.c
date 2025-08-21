//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    char *host = "smtp.gmail.com";
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char *helo = "HELO localhost\r\n";
    send(sock, helo, strlen(helo), 0);

    char *mail = "MAIL FROM: <sender@example.com>\r\n";
    send(sock, mail, strlen(mail), 0);

    char *rcpt = "RCPT TO: <recipient@example.com>\r\n";
    send(sock, rcpt, strlen(rcpt), 0);

    char *data = "DATA\r\n";
    send(sock, data, strlen(data), 0);

    char *subject = "Subject: Test Email\r\n";
    send(sock, subject, strlen(subject), 0);

    char *body = "This is a test email.\r\n";
    send(sock, body, strlen(body), 0);

    char *dot = ".\r\n";
    send(sock, dot, strlen(dot), 0);

    char *quit = "QUIT\r\n";
    send(sock, quit, strlen(quit), 0);

    close(sock);

    return 0;
}