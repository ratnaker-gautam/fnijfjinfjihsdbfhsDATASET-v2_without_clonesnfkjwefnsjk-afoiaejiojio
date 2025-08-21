//Falcon-180B DATASET v1.0 Category: Email Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 1000

typedef struct {
    char from[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* from, char* subject, char* body) {
    strncpy(emails[num_emails].from, from, MAX_EMAIL_LENGTH);
    strncpy(emails[num_emails].subject, subject, MAX_EMAIL_LENGTH);
    strncpy(emails[num_emails].body, body, MAX_EMAIL_LENGTH);
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
}

void print_emails() {
    printf("From\tSubject\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].from, emails[i].subject, ctime(&emails[i].timestamp));
    }
}

void search_emails(char* query) {
    printf("Searching for '%s'...\n", query);
    for (int i = 0; i < num_emails; i++) {
        if (strstr(emails[i].from, query) || strstr(emails[i].subject, query) || strstr(emails[i].body, query)) {
            printf("Found email:\n");
            printf("From: %s\n", emails[i].from);
            printf("Subject: %s\n", emails[i].subject);
            printf("Body: %s\n", emails[i].body);
        }
    }
}

int main() {
    add_email("sender@example.com", "Hello World", "This is a test email. ");
    add_email("sender2@example.com", "Another Test", "This is another test email. ");
    print_emails();
    search_emails("test");
    return 0;
}