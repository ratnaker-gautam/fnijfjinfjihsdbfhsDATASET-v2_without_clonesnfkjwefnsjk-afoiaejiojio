//MISTRAL-7B DATASET v1.0 Category: Building a SMTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char *helo_str = "HELO BeautifulMind.com";
    char *mail_from_str = "MAIL FROM:<sender@BeautifulMind.com>";
    char *rcpt_to_str = "RCPT TO:<recipient@example.com>";
    char *data_str = "DATA";
    char *subject = "Subject: Testing SMTP\r\n";
    char *body = "Hello World!\r\n.\r\n";
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) die("ERROR opening socket");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0)
        die("ERROR converting IP to binary form");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        die("ERROR connecting");

    write(sockfd, helo_str, strlen(helo_str));
    printf("250 BeautifulMind.com Hello BeautifulMind.com\n");

    write(sockfd, mail_from_str, strlen(mail_from_str));
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    write(sockfd, rcpt_to_str, strlen(rcpt_to_str));
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    write(sockfd, data_str, strlen(data_str));
    printf("354 End data with <CR> <LF> <CR> <LF>\n");

    write(sockfd, subject, strlen(subject));
    write(sockfd, body, strlen(body));

    write(sockfd, "\r\n.\r\n", 3);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    close(sockfd);

    return 0;
}