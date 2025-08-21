//Falcon-180B DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define SUBJECT_LENGTH 80
#define BODY_LENGTH 1024
#define DATE_LENGTH 30
#define TIME_LENGTH 9

typedef struct email {
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
    time_t timestamp;
    char date[DATE_LENGTH];
    char time[TIME_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached.\n");
        return;
    }

    emails[num_emails].subject[0] = '\0';
    emails[num_emails].body[0] = '\0';

    strncpy(emails[num_emails].subject, subject, SUBJECT_LENGTH - 1);
    strncpy(emails[num_emails].body, body, BODY_LENGTH - 1);

    time_t now = time(NULL);
    strftime(emails[num_emails].date, DATE_LENGTH, "%Y-%m-%d", localtime(&now));
    strftime(emails[num_emails].time, TIME_LENGTH, "%H:%M:%S", localtime(&now));

    emails[num_emails].timestamp = now;
    num_emails++;
}

void print_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }

    printf("Subject: %s\n", emails[index].subject);
    printf("Body: %s\n", emails[index].body);
    printf("Date: %s\n", emails[index].date);
    printf("Time: %s\n\n", emails[index].time);
}

void print_all_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    for (int i = 0; i < num_emails; i++) {
        print_email(i);
    }
}

int main() {
    add_email("Test Email", "This is a test email.");
    add_email("Another Email", "This is another email.");

    print_all_emails();

    return 0;
}