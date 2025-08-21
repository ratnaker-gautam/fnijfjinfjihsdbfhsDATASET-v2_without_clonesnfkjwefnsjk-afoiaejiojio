//Falcon-180B DATASET v1.0 Category: Email Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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

void add_email(char* from, char* to, char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Cannot add more emails. Maximum limit reached.\n");
        return;
    }

    strcpy(emails[num_emails].from, from);
    strcpy(emails[num_emails].to, to);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);

    time(&emails[num_emails].timestamp);

    num_emails++;
}

void print_emails() {
    printf("From\tTo\tSubject\tBody\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\t%s\t%s\n", emails[i].from, emails[i].to, emails[i].subject, emails[i].body, ctime(&emails[i].timestamp));
    }
}

void search_emails(char* query) {
    printf("Searching for emails containing '%s'...\n", query);
    for (int i = 0; i < num_emails; i++) {
        if (strstr(emails[i].from, query) || strstr(emails[i].to, query) || strstr(emails[i].subject, query) || strstr(emails[i].body, query)) {
            printf("%s\t%s\t%s\t%s\t%s\n", emails[i].from, emails[i].to, emails[i].subject, emails[i].body, ctime(&emails[i].timestamp));
        }
    }
}

int main() {
    add_email("john@example.com", "jane@example.com", "Hello World", "This is a test email.");
    add_email("john@example.com", "jane@example.com", "Testing 123", "Another test email.");

    print_emails();

    search_emails("test");

    return 0;
}