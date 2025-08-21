//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 80
#define MAX_BODY_LENGTH 1000

struct Email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
};

void print_email(struct Email email) {
    printf("Subject: %s\n", email.subject);
    printf("Timestamp: %s\n", ctime(&email.timestamp));
    printf("Body:\n%s\n", email.body);
}

int main() {
    char input[1000];
    char *subject_start, *body_start;
    int email_count = 0;
    struct Email emails[MAX_EMAILS];

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (email_count >= MAX_EMAILS) {
            printf("Too many emails.\n");
            break;
        }

        subject_start = strstr(input, "Subject:");
        body_start = strstr(input, "\n\n");

        if (subject_start == NULL || body_start == NULL) {
            printf("Invalid email format.\n");
            continue;
        }

        *subject_start++ = '\0';
        *body_start = '\0';

        strncpy(emails[email_count].subject, subject_start, MAX_SUBJECT_LENGTH);
        strncpy(emails[email_count].body, body_start + 2, MAX_BODY_LENGTH);

        emails[email_count].timestamp = time(NULL);
        email_count++;
    }

    for (int i = 0; i < email_count; i++) {
        print_email(emails[i]);
    }

    return 0;
}