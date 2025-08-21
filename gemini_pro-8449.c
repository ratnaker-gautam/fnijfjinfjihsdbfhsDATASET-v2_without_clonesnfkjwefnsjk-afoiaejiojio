//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_EMAIL_SIZE 10240
#define MAX_EMAIL_COUNT 10
#define MAIL_SERVER "localhost"
#define MAIL_PORT 25

struct email {
    char from[256];
    char to[256];
    char subject[256];
    char body[MAX_EMAIL_SIZE];
};

struct email_queue {
    struct email emails[MAX_EMAIL_COUNT];
    int head;
    int tail;
};

int send_email(struct email *email) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_EMAIL_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(MAIL_PORT);
    server_addr.sin_addr.s_addr = inet_addr(MAIL_SERVER);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    sprintf(buffer, "HELO %s\r\n", MAIL_SERVER);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "MAIL FROM: <%s>\r\n", email->from);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "RCPT TO: <%s>\r\n", email->to);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "From: %s\r\n", email->from);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "To: %s\r\n", email->to);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "Subject: %s\r\n", email->subject);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, "\r\n%s\r\n", email->body);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    sprintf(buffer, ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return -1;
    }

    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return -1;
    }

    close(sockfd);

    return 0;
}

int main() {
    struct email_queue queue;
    struct email email;

    queue.head = 0;
    queue.tail = 0;

    strcpy(email.from, "sender@example.com");
    strcpy(email.to, "recipient@example.com");
    strcpy(email.subject, "Test Email");
    strcpy(email.body, "This is a test email.");

    if (send_email(&email) < 0) {
        perror("send_email");
        return -1;
    }

    return 0;
}