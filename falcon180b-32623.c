//Falcon-180B DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LEN 2048
#define MAX_SUBJECT_LEN 256
#define MAX_FROM_LEN 256
#define MAX_TO_LEN 256
#define MAX_BODY_LEN 8192

typedef struct {
    char from[MAX_FROM_LEN];
    char to[MAX_TO_LEN];
    char subject[MAX_SUBJECT_LEN];
    time_t timestamp;
    char body[MAX_BODY_LEN];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *from, char *to, char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    Email new_email;
    strcpy(new_email.from, from);
    strcpy(new_email.to, to);
    strcpy(new_email.subject, subject);
    new_email.timestamp = time(NULL);
    strcpy(new_email.body, body);

    emails[num_emails++] = new_email;
}

void print_email(int index) {
    if (index >= 0 && index < num_emails) {
        Email email = emails[index];

        printf("From: %s\n", email.from);
        printf("To: %s\n", email.to);
        printf("Subject: %s\n", email.subject);
        printf("Timestamp: %s\n", ctime(&email.timestamp));
        printf("Body:\n%s\n", email.body);
    } else {
        printf("Invalid email index.\n");
    }
}

void delete_email(int index) {
    if (index >= 0 && index < num_emails) {
        num_emails--;

        for (int i = index; i < num_emails; i++) {
            emails[i] = emails[i+1];
        }
    } else {
        printf("Invalid email index.\n");
    }
}

int main() {
    add_email("sender@example.com", "recipient@example.com", "Hello World!", "This is a test email.");
    add_email("sender2@example.com", "recipient2@example.com", "Test Email", "This is another test email.");

    print_email(0);
    print_email(1);

    delete_email(0);

    print_email(0);
    print_email(1);

    return 0;
}