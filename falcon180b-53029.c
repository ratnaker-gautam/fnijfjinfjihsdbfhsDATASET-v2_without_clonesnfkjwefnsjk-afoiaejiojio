//Falcon-180B DATASET v1.0 Category: Email Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define DELIMITER ","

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

void print_emails() {
    printf("Subject,Body,Timestamp\n");

    for (int i = 0; i < num_emails; i++) {
        printf("%s,%s,%s\n", emails[i].subject, emails[i].body, ctime(&emails[i].timestamp));
    }
}

void search_emails(char* query) {
    char* token = strtok(query, DELIMITER);

    while (token!= NULL) {
        bool found = false;

        for (int i = 0; i < num_emails; i++) {
            if (strstr(emails[i].subject, token) || strstr(emails[i].body, token)) {
                printf("Found email:\n");
                printf("Subject: %s\n", emails[i].subject);
                printf("Body: %s\n", emails[i].body);
                printf("Timestamp: %s\n\n", ctime(&emails[i].timestamp));

                found = true;
            }
        }

        if (!found) {
            printf("No emails found with subject or body containing '%s'.\n", token);
        }

        token = strtok(NULL, DELIMITER);
    }
}

int main() {
    add_email("Test email", "This is a test email.");
    add_email("Another email", "This is another email.");

    print_emails();

    search_emails("email");

    return 0;
}