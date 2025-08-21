//Falcon-180B DATASET v1.0 Category: Email Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char from[MAX_SUBJECT_LENGTH];
    char to[MAX_SUBJECT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email inbox[100];
int inbox_count = 0;

void add_email(Email email) {
    inbox[inbox_count] = email;
    inbox_count++;
}

int main() {
    int choice;
    do {
        printf("Welcome to the Love Letter Email Client!\n");
        printf("1. Compose an email\n");
        printf("2. Check inbox\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            compose_email();
            break;
        case 2:
            check_inbox();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}

void compose_email() {
    char from[MAX_SUBJECT_LENGTH];
    char to[MAX_SUBJECT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];

    printf("Enter your name: ");
    scanf("%s", from);
    printf("Enter your lover's name: ");
    scanf("%s", to);
    printf("Enter the subject: ");
    scanf("%s", subject);

    printf("Enter your heartfelt message:\n");
    fgets(body, MAX_BODY_LENGTH, stdin);
    body[strcspn(body, "\r")] = '\0';

    Email email = {
       .from = from,
       .to = to,
       .subject = subject,
       .body = body,
       .timestamp = time(NULL)
    };

    add_email(email);
    printf("Email sent successfully!\n");
}

void check_inbox() {
    if (inbox_count == 0) {
        printf("No emails in inbox.\n");
        return;
    }

    printf("Inbox:\n");
    for (int i = 0; i < inbox_count; i++) {
        Email email = inbox[i];
        printf("%s: %s\n", ctime(&email.timestamp), email.subject);
    }
}