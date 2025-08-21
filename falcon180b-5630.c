//Falcon-180B DATASET v1.0 Category: Email Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 50
#define MAX_BODY_LENGTH 500

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int read;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* from, char* to, char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    strcpy(emails[num_emails].from, from);
    strcpy(emails[num_emails].to, to);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    emails[num_emails].read = 0;

    num_emails++;
}

void print_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }

    if (emails[index].read) {
        printf("You have already read this email.\n");
        return;
    }

    printf("From: %s\n", emails[index].from);
    printf("To: %s\n", emails[index].to);
    printf("Subject: %s\n", emails[index].subject);
    printf("Body:\n%s\n", emails[index].body);

    emails[index].read = 1;
}

int main() {
    add_email("sender@example.com", "recipient@example.com", "Hello", "How are you?");
    add_email("spam@example.com", "recipient@example.com", "Buy now", "Limited time offer!");

    int choice;
    while (1) {
        printf("1. Read email\n2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index;
            printf("Enter email index: ");
            scanf("%d", &index);
            print_email(index);
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}