//Falcon-180B DATASET v1.0 Category: Email Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define EMAIL_LENGTH 1000
#define SUBJECT_LENGTH 200
#define BODY_LENGTH 5000

typedef struct {
    char from[EMAIL_LENGTH];
    char to[EMAIL_LENGTH];
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *from, char *to, char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email storage is full.\n");
        return;
    }

    Email *email = &emails[num_emails];
    strcpy(email->from, from);
    strcpy(email->to, to);
    strcpy(email->subject, subject);
    strcpy(email->body, body);
    email->timestamp = time(NULL);

    num_emails++;
}

void print_emails() {
    printf("From\tTo\tSubject\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        Email *email = &emails[i];
        printf("%s\t%s\t%s\t%s\n", email->from, email->to, email->subject, ctime(&email->timestamp));
    }
}

int main() {
    add_email("sender@example.com", "recipient@example.com", "Test Email", "Hello, World!");
    add_email("sender2@example.com", "recipient2@example.com", "Another Test Email", "How are you doing?");

    print_emails();

    return 0;
}