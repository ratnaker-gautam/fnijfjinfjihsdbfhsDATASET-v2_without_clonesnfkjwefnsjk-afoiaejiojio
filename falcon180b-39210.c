//Falcon-180B DATASET v1.0 Category: Email Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct email {
    char sender[MAX_EMAILS];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(Email* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: maximum number of emails reached.\n");
        return;
    }
    strcpy(emails[num_emails].sender, email->sender);
    strcpy(emails[num_emails].subject, email->subject);
    strcpy(emails[num_emails].body, email->body);
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
}

void print_emails() {
    printf("Sender | Subject | Timestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s | %s | %s\n", emails[i].sender, emails[i].subject, ctime(&emails[i].timestamp));
    }
}

int main() {
    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        Email email = { 0 };
        int subject_start = 0, body_start = 0;
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] == ':') {
                if (subject_start == 0) {
                    subject_start = i + 1;
                } else if (body_start == 0) {
                    body_start = i + 1;
                }
            }
        }
        strncpy(email.sender, input, subject_start - 1);
        email.sender[subject_start - 1] = '\0';
        strncpy(email.subject, input + subject_start, body_start - subject_start - 1);
        email.subject[body_start - subject_start - 1] = '\0';
        strncpy(email.body, input + body_start, strlen(input) - body_start);
        email.body[strlen(input) - body_start] = '\0';
        add_email(&email);
    }
    print_emails();
    return 0;
}