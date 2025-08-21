//Falcon-180B DATASET v1.0 Category: Email Client ; Style: creative
/*
 * C Email Client Example Program
 * Author: [Your Name Here]
 * Date: [Date Here]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

int num_emails = 0;
Email emails[MAX_EMAILS];

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: email limit reached.\n");
        return;
    }

    Email email;
    strncpy(email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(email.body, body, MAX_BODY_LENGTH);
    email.timestamp = time(NULL);

    emails[num_emails++] = email;
}

void print_emails() {
    printf("Subject\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\n", emails[i].subject, ctime(&emails[i].timestamp));
    }
}

int main() {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];

    while (1) {
        printf("Enter subject: ");
        fgets(subject, MAX_SUBJECT_LENGTH, stdin);
        subject[strcspn(subject, "\n")] = '\0';

        printf("Enter body: ");
        fgets(body, MAX_BODY_LENGTH, stdin);
        body[strcspn(body, "\n")] = '\0';

        add_email(subject, body);
    }

    return 0;
}