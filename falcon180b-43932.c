//Falcon-180B DATASET v1.0 Category: Email Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 1024

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(Email* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }
    memcpy(&emails[num_emails], email, sizeof(Email));
    num_emails++;
}

void print_emails() {
    printf("Email | From | To | Subject | Body | Timestamp\n");
    for (int i = 0; i < num_emails; i++) {
        Email* email = &emails[i];
        printf("%d | %s | %s | %s | %s | %s\n", i+1, email->from, email->to, email->subject, email->body, ctime(&email->timestamp));
    }
}

int main() {
    add_email(&(Email) {
       .from = "sender@example.com",
       .to = "recipient@example.com",
       .subject = "Test Email",
       .body = "Hello, world!",
       .timestamp = time(NULL)
    });

    add_email(&(Email) {
       .from = "another_sender@example.com",
       .to = "recipient@example.com",
       .subject = "Another Test Email",
       .body = "How are you doing?",
       .timestamp = time(NULL)
    });

    print_emails();

    return 0;
}