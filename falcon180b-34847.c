//Falcon-180B DATASET v1.0 Category: Email Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(Email* new_email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox full.\n");
        return;
    }
    memcpy(&emails[num_emails], new_email, sizeof(Email));
    num_emails++;
}

void print_emails() {
    if (num_emails == 0) {
        printf("Inbox is empty.\n");
        return;
    }
    printf("Inbox:\n");
    for (int i = 0; i < num_emails; i++) {
        Email* email = &emails[i];
        printf("%d. From: %s\n", i+1, email->from);
        printf("To: %s\n", email->to);
        printf("Subject: %s\n", email->subject);
        printf("Body:\n%s\n\n", email->body);
    }
}

int main() {
    srand(time(NULL));
    add_email(&(Email){
       .from = "sender1@example.com",
       .to = "recipient1@example.com",
       .subject = "Test email",
       .body = "Hello, world!",
       .timestamp = time(NULL)
    });
    add_email(&(Email){
       .from = "sender2@example.com",
       .to = "recipient2@example.com",
       .subject = "Another test email",
       .body = "How are you doing?",
       .timestamp = time(NULL)
    });
    print_emails();
    return 0;
}