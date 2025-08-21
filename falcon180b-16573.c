//Falcon-180B DATASET v1.0 Category: Email Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECT_LENGTH 80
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
        printf("Error: Email limit reached.\n");
        return;
    }

    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    time(&emails[num_emails].timestamp);

    num_emails++;
}

void display_emails() {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    printf("Subject\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\n", emails[i].subject, ctime(&emails[i].timestamp));
    }
}

void search_emails(char* keyword) {
    if (num_emails == 0) {
        printf("No emails found.\n");
        return;
    }

    printf("Subject\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        if (strstr(emails[i].subject, keyword)!= NULL || strstr(emails[i].body, keyword)!= NULL) {
            printf("%s\t%s\n", emails[i].subject, ctime(&emails[i].timestamp));
        }
    }
}

int main() {
    add_email("Test Email", "This is a test email.");
    add_email("Another Email", "This is another email.");

    display_emails();

    search_emails("email");

    return 0;
}