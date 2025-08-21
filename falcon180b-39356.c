//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 80
#define MAX_BODY_LENGTH 1024

typedef struct {
    char from[MAX_EMAILS][100];
    char subject[MAX_EMAILS][MAX_SUBJECT_LENGTH];
    char body[MAX_EMAILS][MAX_BODY_LENGTH];
    int num_emails;
} EmailClient;

void init_email_client(EmailClient* client) {
    client->num_emails = 0;
}

void add_email(EmailClient* client, const char* from, const char* subject, const char* body) {
    if (client->num_emails >= MAX_EMAILS) {
        printf("Error: Too many emails.\n");
        return;
    }

    strcpy(client->from[client->num_emails], from);
    strcpy(client->subject[client->num_emails], subject);
    strcpy(client->body[client->num_emails], body);

    client->num_emails++;
}

void print_emails(EmailClient* client) {
    int i;

    for (i = 0; i < client->num_emails; i++) {
        printf("From: %s\n", client->from[i]);
        printf("Subject: %s\n", client->subject[i]);
        printf("Body:\n%s\n\n", client->body[i]);
    }
}

int main() {
    EmailClient client;
    init_email_client(&client);

    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strncmp(input, "From:", 5) == 0) {
            char* from = strtok(input, " ");
            char* subject = strtok(NULL, " ");
            char* body = strtok(NULL, "\n");

            if (from == NULL || subject == NULL || body == NULL) {
                printf("Error: Invalid email format.\n");
            } else {
                add_email(&client, from, subject, body);
            }
        }
    }

    print_emails(&client);

    return 0;
}