//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define EPS 0.000001

// Define a struct to represent an email message
struct email {
    char *from;
    char *to;
    char *subject;
    char *body;
    int size;
};

// Function to create a new email message
struct email new_email(char *from, char *to, char *subject, char *body) {
    struct email e = {from, to, subject, body, strlen(body)};
    return e;
}

// Function to print an email message
void print_email(struct email e) {
    printf("From: %s\nTo: %s\nSubject: %s\nBody: %s\n", e.from, e.to, e.subject, e.body);
}

// Function to compare two email messages
int cmp_emails(struct email e1, struct email e2) {
    return strcmp(e1.from, e2.from) + strcmp(e1.to, e2.to) + strcmp(e1.subject, e2.subject) + strcmp(e1.body, e2.body);
}

// Function to sort a list of email messages
void sort_emails(struct email *emails) {
    qsort(emails, sizeof(struct email), cmp_emails, NULL);
}

int main() {
    struct email emails[] = {
        new_email("john@example.com", "jane@example.com", "Hello", "How are you?"),
        new_email("jane@example.com", "john@example.com", "Hi", "I'm fine, thank you"),
        new_email("john@example.com", "bob@example.com", "Test", "1234567890"),
        new_email("bob@example.com", "john@example.com", "Re: Test", "Thank you for your email")
    };

    int n = sizeof(emails) / sizeof(emails[0]);

    sort_emails(emails);

    for (int i = 0; i < n; i++) {
        print_email(emails[i]);
    }

    return 0;
}