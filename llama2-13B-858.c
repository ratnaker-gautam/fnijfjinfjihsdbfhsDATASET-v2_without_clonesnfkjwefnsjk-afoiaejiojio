//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_MESSAGE_SIZE 512

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    int sock;
    struct email email;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    email.from = "user@example.com";
    email.to = "recipient@example.com";
    email.subject = "Test Email";
    email.message = "This is a test email.";

    sendmail(sock, email.from, email.to, email.subject, email.message);

    close(sock);

    return 0;
}

void sendmail(int sock, char *from, char *to, char *subject, char *message) {
    int len;
    char buffer[MAX_MESSAGE_SIZE];

    len = snprintf(buffer, MAX_MESSAGE_SIZE, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s",
                   from, to, subject, message);

    if (len >= MAX_MESSAGE_SIZE) {
        perror("message too long");
        exit(1);
    }

    send(sock, buffer, len, 0);
}