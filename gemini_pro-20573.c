//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_BUF 1024

char buf[MAX_BUF];
char *host, *user, *pass, *to, *subject, *body;

void usage() {
    printf("Usage: %s <host> <user> <pass> <to> <subject> <body>\n", __FILE__);
    exit(1);
}

void parse_args(int argc, char *argv[]) {
    if (argc != 7)
        usage();
    host = argv[1];
    user = argv[2];
    pass = argv[3];
    to = argv[4];
    subject = argv[5];
    body = argv[6];
}

void send_mail() {
    sprintf(buf, "EHLO %s\r\n", host);
    send_cmd(buf);
    sprintf(buf, "AUTH LOGIN\r\n");
    send_cmd(buf);
    sprintf(buf, "%s\r\n", user);
    send_cmd(buf);
    sprintf(buf, "%s\r\n", pass);
    send_cmd(buf);
    sprintf(buf, "MAIL FROM: <%s>\r\n", user);
    send_cmd(buf);
    sprintf(buf, "RCPT TO: <%s>\r\n", to);
    send_cmd(buf);
    sprintf(buf, "DATA\r\n");
    send_cmd(buf);
    sprintf(buf, "From: %s\r\n", user);
    send_cmd(buf);
    sprintf(buf, "To: %s\r\n", to);
    send_cmd(buf);
    sprintf(buf, "Subject: %s\r\n", subject);
    send_cmd(buf);
    sprintf(buf, "\r\n%s\r\n", body);
    send_cmd(buf);
    sprintf(buf, ".\r\n");
    send_cmd(buf);
    sprintf(buf, "QUIT\r\n");
    send_cmd(buf);
}

void send_cmd(char *cmd) {
    int len = strlen(cmd);
    printf("%s", cmd);
    fflush(stdout);
    send(cmd, len);
    recv(buf, MAX_BUF);
    printf("%s", buf);
}

int main(int argc, char *argv[]) {
    parse_args(argc, argv);
    send_mail();
    return 0;
}