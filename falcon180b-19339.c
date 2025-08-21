//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECTS 100
#define MAX_SUBJECT_LENGTH 50
#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_LINES 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} email_t;

email_t emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* email) {
    strncpy(emails[num_emails].subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(emails[num_emails].email, email, MAX_EMAIL_LENGTH);
    num_emails++;
}

void print_emails() {
    int i;
    for (i = 0; i < num_emails; i++) {
        printf("%s <%s>\n", emails[i].subject, emails[i].email);
    }
}

int main() {
    FILE* input_file;
    char line[MAX_LINES];
    char subject[MAX_SUBJECT_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    int in_subject = 0;

    input_file = fopen("emails.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINES, input_file)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (line[i] == ':') {
                in_subject = 1;
            } else if (line[i] == '>') {
                in_subject = 0;
            }

            if (in_subject) {
                strncat(subject, &line[i], MAX_SUBJECT_LENGTH - strlen(subject) - 1);
            } else {
                strncat(email, &line[i], MAX_EMAIL_LENGTH - strlen(email) - 1);
            }
        }

        if (in_subject && strlen(subject) > 0) {
            add_email(subject, email);
            memset(subject, 0, MAX_SUBJECT_LENGTH);
            memset(email, 0, MAX_EMAIL_LENGTH);
        }
    }

    fclose(input_file);

    print_emails();

    return 0;
}