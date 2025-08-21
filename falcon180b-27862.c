//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECTS 100
#define MAX_LINES 1000
#define MAX_EMAILS 1000

typedef struct {
    char subject[MAX_SUBJECTS];
    char lines[MAX_LINES];
    char email[MAX_EMAILS];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *subject, char *lines, char *email) {
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].lines, lines);
    strcpy(emails[num_emails].email, email);
    num_emails++;
}

int compare_emails(const void *a, const void *b) {
    Email *email_a = (Email *) a;
    Email *email_b = (Email *) b;
    return strcmp(email_a->email, email_b->email);
}

void sort_emails() {
    qsort(emails, num_emails, sizeof(Email), compare_emails);
}

void print_emails() {
    for (int i = 0; i < num_emails; i++) {
        printf("Subject: %s\n", emails[i].subject);
        printf("Lines: %s\n", emails[i].lines);
        printf("Email: %s\n\n", emails[i].email);
    }
}

int main() {
    char subject[MAX_SUBJECTS];
    char lines[MAX_LINES];
    char email[MAX_EMAILS];

    printf("Enter the number of emails: ");
    scanf("%d", &num_emails);

    for (int i = 0; i < num_emails; i++) {
        printf("Enter the subject for email %d: ", i + 1);
        scanf("%s", subject);
        printf("Enter the lines for email %d: ", i + 1);
        scanf("%s", lines);
        printf("Enter the email for email %d: ", i + 1);
        scanf("%s", email);
        add_email(subject, lines, email);
    }

    sort_emails();
    print_emails();

    return 0;
}