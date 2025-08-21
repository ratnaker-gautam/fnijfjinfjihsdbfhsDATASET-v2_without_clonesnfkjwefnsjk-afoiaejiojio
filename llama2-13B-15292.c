//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_MAILBOX_SIZE 1024
#define MAX_MAIL_SIZE 10240

struct mailbox {
    char *name;
    char *message;
    struct mailbox *next;
};

struct mail {
    char *from;
    char *to;
    char *subject;
    char *body;
    struct mail *next;
};

int main(void) {
    struct mailbox *mailbox = NULL;
    struct mail *mail = NULL;
    char line[1024];

    // Create a mailbox for the knight
    mailbox = (struct mailbox *) malloc(sizeof(struct mailbox));
    mailbox->name = "Sir Lancelot";
    mailbox->message = NULL;
    mailbox->next = NULL;

    // Create a mail for the knight
    mail = (struct mail *) malloc(sizeof(struct mail));
    mail->from = "King Arthur";
    mail->to = "Sir Lancelot";
    mail->subject = "Urgent Message";
    mail->body = "The kingdom is under attack! Come to the throne room immediately.";
    mail->next = NULL;

    // Add the mail to the mailbox
    mailbox->message = mail;

    // Print the mailbox contents
    print_mailbox(mailbox);

    // Add more mails to the mailbox
    struct mail *new_mail = (struct mail *) malloc(sizeof(struct mail));
    new_mail->from = "Sir Gawain";
    new_mail->to = "Sir Lancelot";
    new_mail->subject = "Request for a duel";
    new_mail->body = "I challenge thee to a duel at dawn!";
    new_mail->next = NULL;
    mailbox->message = new_mail;

    // Print the mailbox contents again
    print_mailbox(mailbox);

    return 0;
}

void print_mailbox(struct mailbox *mailbox) {
    struct mail *mail = mailbox->message;

    printf("Mailbox for Sir Lancelot:\n");
    while (mail != NULL) {
        printf("From: %s\n", mail->from);
        printf("To: %s\n", mail->to);
        printf("Subject: %s\n", mail->subject);
        printf("Body: %s\n", mail->body);
        mail = mail->next;
    }
}