//Falcon-180B DATASET v1.0 Category: Email Client ; Style: unmistakable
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

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    Email email;
    strcpy(email.subject, subject);
    strcpy(email.body, body);
    email.timestamp = time(NULL);

    emails[num_emails++] = email;
}

void print_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }

    Email email = emails[index];
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
    printf("Timestamp: %s\n", ctime(&email.timestamp));
}

void sort_emails() {
    for (int i = 0; i < num_emails - 1; i++) {
        for (int j = i + 1; j < num_emails; j++) {
            if (strcmp(emails[i].subject, emails[j].subject) > 0) {
                Email temp = emails[i];
                emails[i] = emails[j];
                emails[j] = temp;
            }
        }
    }
}

int main() {
    add_email("Hello World", "This is a test email. ");
    add_email("Test Email", "This is another test email. ");

    sort_emails();

    print_email(0);
    print_email(1);

    return 0;
}