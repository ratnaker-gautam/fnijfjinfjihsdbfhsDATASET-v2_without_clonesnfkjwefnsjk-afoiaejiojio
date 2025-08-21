//Falcon-180B DATASET v1.0 Category: Email Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(const char* subject, const char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    Email* new_email = &emails[num_emails];
    strcpy(new_email->subject, subject);
    strcpy(new_email->body, body);
    new_email->timestamp = time(NULL);

    num_emails++;
}

void print_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    printf("Email Inbox:\n");
    for (int i = 0; i < num_emails; i++) {
        Email* email = &emails[i];
        printf("%d. %s\n%s\n", i+1, email->subject, email->body);
    }
}

int main() {
    add_email("Welcome to the Email Client", "Thank you for using our email client!");
    add_email("Important Update", "We have updated our privacy policy. Please review it at your earliest convenience.");
    print_emails();

    return 0;
}