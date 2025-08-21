//Falcon-180B DATASET v1.0 Category: Email Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char from[MAX_SUBJECT_LENGTH];
    char to[MAX_SUBJECT_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email* create_email() {
    Email* email = (Email*)malloc(sizeof(Email));
    if (email == NULL) {
        printf("Error: unable to allocate memory for email.\n");
        exit(1);
    }
    memset(email, 0, sizeof(Email));
    return email;
}

void destroy_email(Email* email) {
    free(email);
}

void print_email(Email* email) {
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
    printf("Timestamp: %s\n", ctime(&email->timestamp));
}

int main() {
    // Example usage
    Email* email1 = create_email();
    strcpy(email1->from, "example@example.com");
    strcpy(email1->to, "recipient@example.com");
    strcpy(email1->subject, "Test Email");
    strcpy(email1->body, "Hello, world!");
    email1->timestamp = time(NULL);

    Email* email2 = create_email();
    strcpy(email2->from, "sender@example.com");
    strcpy(email2->to, "recipient@example.com");
    strcpy(email2->subject, "Another Test Email");
    strcpy(email2->body, "How are you doing today?");
    email2->timestamp = time(NULL);

    print_email(email1);
    print_email(email2);

    destroy_email(email1);
    destroy_email(email2);

    return 0;
}