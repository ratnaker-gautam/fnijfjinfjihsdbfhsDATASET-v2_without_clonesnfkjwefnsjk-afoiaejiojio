//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAIL_LEN 256
#define MAX_SUBJECT_LEN 128
#define MAX_BODY_LEN 1024
#define MAX_RECIPIENTS 10

typedef struct email_recipient {
    char email[MAX_EMAIL_LEN];
} email_recipient_t;

typedef struct email {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
    email_recipient_t recipients[MAX_RECIPIENTS];
    int num_recipients;
    int status; // 0 = unread, 1 = read, 2 = deleted
} email_t;

typedef struct mailing_list {
    char name[64];
    email_t emails[100];
    int num_emails;
} mailing_list_t;

void create_mailing_list(mailing_list_t *list, char *name) {
    strcpy(list->name, name);
    list->num_emails = 0;
}

void add_email_to_list(mailing_list_t *list, email_t *email) {
    list->emails[list->num_emails] = *email;
    list->num_emails++;
}

void send_email(mailing_list_t *list, email_t *email) {
    for (int i = 0; i < list->num_emails; i++) {
        email_t *email = &list->emails[i];
        for (int j = 0; j < email->num_recipients; j++) {
            // Send the email to the recipient
            printf("Sending email to %s\n", email->recipients[j].email);
        }
    }
}

void read_email(mailing_list_t *list, int email_index) {
    email_t *email = &list->emails[email_index];
    email->status = 1; // Mark the email as read
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
}

void delete_email(mailing_list_t *list, int email_index) {
    email_t *email = &list->emails[email_index];
    email->status = 2; // Mark the email as deleted
    for (int i = email_index; i < list->num_emails - 1; i++) {
        list->emails[i] = list->emails[i + 1];
    }
    list->num_emails--;
}

void print_mailing_list(mailing_list_t *list) {
    printf("Mailing list: %s\n", list->name);
    for (int i = 0; i < list->num_emails; i++) {
        email_t *email = &list->emails[i];
        printf("Email %d:\n", i + 1);
        printf("Subject: %s\n", email->subject);
        printf("Body: %s\n", email->body);
        printf("Recipients:\n");
        for (int j = 0; j < email->num_recipients; j++) {
            printf(" - %s\n", email->recipients[j].email);
        }
        printf("\n");
    }
}

int main() {
    mailing_list_t list;
    create_mailing_list(&list, "My Mailing List");

    email_t email;
    strcpy(email.subject, "Hello world");
    strcpy(email.body, "This is a test email.");
    email.num_recipients = 1;
    strcpy(email.recipients[0].email, "recipient@example.com");

    add_email_to_list(&list, &email);

    send_email(&list, &list.emails[0]);
    read_email(&list, 0);
    delete_email(&list, 0);

    print_mailing_list(&list);

    return 0;
}