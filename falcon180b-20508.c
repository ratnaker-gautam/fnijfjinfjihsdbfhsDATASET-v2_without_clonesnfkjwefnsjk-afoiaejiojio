//Falcon-180B DATASET v1.0 Category: Email Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 80
#define MAX_BODY_LENGTH 1024

typedef struct {
    char from[100];
    char to[100];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* from, char* to, char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached.\n");
        return;
    }
    strcpy(emails[num_emails].from, from);
    strcpy(emails[num_emails].to, to);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
}

void list_emails() {
    printf("Email list:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s -> %s (%s): %s\n", emails[i].from, emails[i].to, emails[i].subject, ctime(&emails[i].timestamp));
    }
}

void search_emails(char* query) {
    int matches = 0;
    for (int i = 0; i < num_emails; i++) {
        if (strstr(emails[i].from, query) || strstr(emails[i].to, query) || strstr(emails[i].subject, query) || strstr(emails[i].body, query)) {
            printf("%s -> %s (%s): %s\n", emails[i].from, emails[i].to, emails[i].subject, ctime(&emails[i].timestamp));
            matches++;
        }
    }
    if (matches == 0) {
        printf("No matches found.\n");
    }
}

int main() {
    add_email("sender@example.com", "recipient@example.com", "Test email", "Hello, world!");
    add_email("sender@example.com", "recipient2@example.com", "Another test", "How are you doing?");
    list_emails();
    search_emails("test");
    return 0;
}