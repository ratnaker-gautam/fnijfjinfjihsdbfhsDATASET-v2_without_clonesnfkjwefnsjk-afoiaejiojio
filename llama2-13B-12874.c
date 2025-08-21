//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MAILBOX_SIZE 1024 * 1024
#define MAX_EMAIL_SIZE 1024 * 1024
#define PORT 25

struct mailbox {
    char *subject;
    char *body;
    char *from;
    char *to;
    int size;
};

struct email {
    struct mailbox mailbox;
    struct mailbox reply;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char *mailbox_message = "Hello, this is a test email.";
    struct mailbox mailbox = {
        .subject = "Test Email",
        .body = mailbox_message,
        .from = "test@example.com",
        .to = "recipient@example.com",
        .size = strlen(mailbox_message)
    };

    char *reply_message = "Hello, this is a test reply email.";
    struct email email = {
        .mailbox = mailbox,
        .reply = {
            .subject = "Test Reply Email",
            .body = reply_message,
            .from = "test@example.com",
            .to = "recipient@example.com",
            .size = strlen(reply_message)
        }
    };

    send(sock, &email, sizeof(email), 0);

    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    printf("%s", buffer);

    close(sock);
    return 0;
}