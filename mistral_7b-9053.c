//MISTRAL-7B DATASET v1.0 Category: Email Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_EMAILS 10
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(const char *name, const char *email) {
    if (num_emails < MAX_EMAILS) {
        strcpy(emails[num_emails].name, name);
        strcpy(emails[num_emails].email, email);
        num_emails++;
    } else {
        printf("Error: Mailbox is full!\n");
    }
}

void send_email(const char *sender, const char *receiver, const char *message) {
    int i;

    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, receiver) == 0) {
            if (strcmp(emails[i].email, sender) != 0) {
                printf("Email sent to %s with message: %s\n", receiver, message);
                return;
            } else {
                printf("Error: You can't send an email to yourself!\n");
                printf("Maybe next time, try sending it to that cute cat next door?\n");
                printf("Meow! Meow! Meow!\n");
                return;
            }
        }
    }

    printf("Error: Recipient not found!\n");
}

int main() {
    add_email("John Doe", "johndoe@example.com");
    add_email("Jane Doe", "janedoe@example.com");

    send_email("johndoe@example.com", "johndoe@example.com", "Hello World!");

    return 0;
}