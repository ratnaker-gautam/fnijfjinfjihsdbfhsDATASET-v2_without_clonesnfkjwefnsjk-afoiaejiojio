//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "smtp.gmail.com"
#define PORT 587
#define USER "your_email@gmail.com"
#define PASS "your_password"

#define MAX_LINE_LEN 1024

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(void) {
    int sock;
    struct sockaddr_in servaddr;
    char buffer[MAX_LINE_LEN];
    const char *login = "LOGIN\r\n";
    const char *user = "USER ";
    const char *pass = "PASS ";
    const char *mail = "MAIL FROM:<";
    const char *rcpt = "RCPT TO:<";
    const char *data = "DATA\r\n";
    const char *subj = "Subject: Test\r\n";
    const char *body = "This is a test email.\r\n";
    const char *end = ".\r\n";

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        die("socket failed");

    if (connect(sock, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
        die("connect failed");

    printf("Connected to SMTP server.\n");

    send(sock, login, strlen(login), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("Login response: %s\n", buffer);

    send(sock, user, strlen(user) + strlen(USER), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("USER response: %s\n", buffer);

    send(sock, pass, strlen(pass) + strlen(PASS), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("PASS response: %s\n", buffer);

    send(sock, mail, strlen(mail) + strlen(USER), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("MAIL FROM response: %s\n", buffer);

    send(sock, rcpt, strlen(rcpt) + strlen(USER), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("RCPT TO response: %s\n", buffer);

    send(sock, data, strlen(data), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("DATA response: %s\n", buffer);

    send(sock, subj, strlen(subj), 0);
    recv(sock, buffer, MAX_LINE_LEN, 0);
    printf("SUBJECT response: %s\n", buffer);

    send(sock, body, strlen(body), 0);
    send(sock, end, strlen(end), 0);

    printf("Email sent.\n");

    close(sock);
    return 0;
}