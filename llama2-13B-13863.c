//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MAILBOX_SIZE 1024
#define MAX_MESSAGE_SIZE 10240

struct mailbox {
    char *subject;
    char *body;
    struct mailbox *next;
};

struct mailserver {
    int sock;
    struct mailbox *mailboxes;
};

void init_mailserver(struct mailserver *server) {
    server->sock = socket(AF_INET, SOCK_STREAM, 0);
    server->mailboxes = NULL;
}

void add_mailbox(struct mailserver *server, char *subject, char *body) {
    struct mailbox *new_box = malloc(sizeof(struct mailbox));
    new_box->subject = subject;
    new_box->body = body;
    new_box->next = server->mailboxes;
    server->mailboxes = new_box;
}

void send_mail(struct mailserver *server, char *to, char *subject, char *body) {
    struct mailbox *box = malloc(sizeof(struct mailbox));
    box->subject = subject;
    box->body = body;
    box->next = NULL;
    send_message(server, to, box);
}

void send_message(struct mailserver *server, char *to, struct mailbox *box) {
    char *message = malloc(MAX_MESSAGE_SIZE);
    message[0] = 'M';
    message[1] = 'E';
    message[2] = 'S';
    message[3] = 'S';
    strcat(message, box->subject);
    strcat(message, ": ");
    strcat(message, box->body);
    send(server->sock, message, strlen(message), 0);
    free(message);
}

void main(void) {
    struct mailserver server;
    init_mailserver(&server);

    char *to = "recipient@example.com";
    char *subject = "Test Email";
    char *body = "This is a test email sent from our innovative C email client!";

    add_mailbox(&server, subject, body);
    send_mail(&server, to, subject, body);

    char *more_mail = "Hello from the mailserver!";
    add_mailbox(&server, "More Mail", more_mail);
    send_mail(&server, to, "More Mail", more_mail);

    // Wait for incoming connections
    while (1) {
        struct mailbox *box = server.mailboxes;
        if (box == NULL) {
            break;
        }
        recv_message(server.sock, box);
        free(box);
    }

    close(server.sock);
}

void recv_message(int sock, struct mailbox *box) {
    char message[MAX_MESSAGE_SIZE];
    recv(sock, message, MAX_MESSAGE_SIZE, 0);
    message[strlen(message)] = '\0';
    printf("%s\n", message);
    free(box);
}