//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_MESSAGE_LENGTH 512

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct email email;
    email.from = "user@example.com";
    email.to = "recipient@example.com";
    email.subject = "Test Email";
    email.message = "This is a test email sent using the synchronous email client.";

    char buffer[1024];
    int len = snprintf(buffer, sizeof(buffer), "HELO emailclient.com\r\n");
    send(sock, buffer, len, 0);

    len = snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", email.from);
    send(sock, buffer, len, 0);

    len = snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", email.to);
    send(sock, buffer, len, 0);

    len = snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sock, buffer, len, 0);

    len = snprintf(buffer, sizeof(buffer), "%s\r\n", email.message);
    send(sock, buffer, len, 0);

    len = snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sock, buffer, len, 0);

    close(sock);
    return 0;
}