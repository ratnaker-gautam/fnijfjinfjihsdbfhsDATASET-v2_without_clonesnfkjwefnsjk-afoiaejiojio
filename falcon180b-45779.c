//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 10000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Email;

void add_email(Email *emails, int *num_emails, char *name, char *email) {
    if (*num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }

    strcpy(emails[*num_emails].name, name);
    strcpy(emails[*num_emails].email, email);
    (*num_emails)++;
}

void remove_email(Email *emails, int *num_emails, char *email) {
    int i;

    for (i = 0; i < *num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            memmove(&emails[i], &emails[i+1], sizeof(Email) * (*num_emails - i - 1));
            (*num_emails)--;
            return;
        }
    }

    printf("Error: Email not found.\n");
}

void print_emails(Email *emails, int num_emails) {
    int i;

    for (i = 0; i < num_emails; i++) {
        printf("%s <%s>\n", emails[i].name, emails[i].email);
    }
}

int main() {
    Email emails[MAX_EMAILS];
    int num_emails = 0;

    add_email(emails, &num_emails, "John Doe", "john@example.com");
    add_email(emails, &num_emails, "Jane Smith", "jane@example.com");

    print_emails(emails, num_emails);

    remove_email(emails, &num_emails, "john@example.com");

    print_emails(emails, num_emails);

    return 0;
}