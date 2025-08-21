//Falcon-180B DATASET v1.0 Category: Email Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECTS 1000
#define MAX_SENDERS 1000
#define MAX_BODY 1000

typedef struct {
    char subject[MAX_SUBJECTS];
    char sender[MAX_SENDERS];
    char body[MAX_BODY];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* sender, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached.\n");
        return;
    }
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].sender, sender);
    strcpy(emails[num_emails].body, body);
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
}

void print_emails() {
    printf("Subject\tSender\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].subject, emails[i].sender, ctime(&emails[i].timestamp));
    }
}

void search_emails(char* query) {
    printf("Search results:\n");
    for (int i = 0; i < num_emails; i++) {
        if (strstr(emails[i].subject, query) || strstr(emails[i].sender, query) || strstr(emails[i].body, query)) {
            printf("%s\t%s\t%s\n", emails[i].subject, emails[i].sender, ctime(&emails[i].timestamp));
        }
    }
}

int main() {
    add_email("Test Email", "sender@example.com", "Hello World!");
    add_email("Another Email", "different@example.com", "Testing the email client.");
    print_emails();
    search_emails("Test");
    return 0;
}