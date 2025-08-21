//Falcon-180B DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 10000

typedef struct {
    char sender[MAX_EMAILS][50];
    char subject[MAX_EMAILS][MAX_SUBJECT_LENGTH];
    char body[MAX_EMAILS][MAX_BODY_LENGTH];
    int num_emails;
} EmailClient;

void initialize_email_client(EmailClient *client) {
    client->num_emails = 0;
}

void add_email(EmailClient *client, char *sender, char *subject, char *body) {
    strcpy(client->sender[client->num_emails], sender);
    strcpy(client->subject[client->num_emails], subject);
    strcpy(client->body[client->num_emails], body);
    client->num_emails++;
}

void print_email_summary(EmailClient *client) {
    printf("Email summary:\n");
    printf("Number of emails: %d\n", client->num_emails);
    for (int i = 0; i < client->num_emails; i++) {
        printf("Sender: %s\n", client->sender[i]);
        printf("Subject: %s\n", client->subject[i]);
        printf("Body:\n%s\n", client->body[i]);
        printf("\n");
    }
}

int main() {
    EmailClient client;
    initialize_email_client(&client);

    char sender[50];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];

    while (1) {
        printf("Enter sender: ");
        scanf("%s", sender);

        printf("Enter subject: ");
        scanf("%s", subject);

        printf("Enter body: ");
        scanf("%[^\n]", body);

        add_email(&client, sender, subject, body);

        char choice;
        printf("Do you want to add another email? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'n') {
            break;
        }
    }

    print_email_summary(&client);

    return 0;
}