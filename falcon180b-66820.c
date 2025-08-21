//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Email;

Email *emails = NULL;
int num_emails = 0;

void add_email(char *subject, char *body, char *email) {
    Email *new_email = malloc(sizeof(Email));
    strcpy(new_email->subject, subject);
    strcpy(new_email->body, body);
    strcpy(new_email->email, email);
    emails = realloc(emails, sizeof(Email) * ++num_emails);
    emails[num_emails - 1] = *new_email;
}

void print_emails() {
    printf("Subject\tBody\tEmail\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].subject, emails[i].body, emails[i].email);
    }
}

int main() {
    char line[1000];
    FILE *file = fopen("emails.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *subject = strtok(line, "\n");
        char *body = strtok(NULL, "\n");
        char *email = strtok(NULL, "\n");

        if (subject == NULL || body == NULL || email == NULL) {
            printf("Invalid email format\n");
            continue;
        }

        add_email(subject, body, email);
    }

    fclose(file);
    print_emails();

    return 0;
}