//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *email, char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: maximum number of emails reached.\n");
        return;
    }

    strcpy(emails[num_emails].email, email);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);

    num_emails++;
}

void remove_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: invalid email index.\n");
        return;
    }

    num_emails--;
    memmove(&emails[index], &emails[index + 1], sizeof(Email) * (num_emails - index));
}

void print_emails() {
    printf("Emails:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%d. Email: %s\nSubject: %s\nBody: %s\n", i + 1, emails[i].email, emails[i].subject, emails[i].body);
    }
}

int main() {
    add_email("test@example.com", "Test subject", "Test body");
    add_email("test2@example.com", "Test subject 2", "Test body 2");
    print_emails();

    remove_email(0);
    print_emails();

    return 0;
}