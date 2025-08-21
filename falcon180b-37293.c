//Falcon-180B DATASET v1.0 Category: Email Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 4096

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(const char *from, const char *to, const char *subject, const char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }
    num_emails++;
    strcpy(emails[num_emails - 1].from, from);
    strcpy(emails[num_emails - 1].to, to);
    strcpy(emails[num_emails - 1].subject, subject);
    strcpy(emails[num_emails - 1].body, body);
    emails[num_emails - 1].timestamp = time(NULL);
}

void print_email(int index) {
    Email *email = &emails[index];
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Received at: %s\n\n", ctime(&email->timestamp));
}

void delete_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }
    num_emails--;
    for (int i = index; i < num_emails; i++) {
        emails[i] = emails[i + 1];
    }
}

int main() {
    add_email("sender@example.com", "recipient@example.com", "Hello, world!", "This is a test email.");
    add_email("sender2@example.com", "recipient@example.com", "Another email", "This is another test email.");
    print_email(0);
    delete_email(1);
    print_email(0);
    return 0;
}