//Falcon-180B DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define SUBJECT_LENGTH 100
#define BODY_LENGTH 1000

struct Email {
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
    time_t timestamp;
};

int email_count = 0;
struct Email emails[MAX_EMAILS];

void add_email(char* subject, char* body) {
    if (email_count >= MAX_EMAILS) {
        printf("Email storage is full!\n");
        return;
    }

    strcpy(emails[email_count].subject, subject);
    strcpy(emails[email_count].body, body);
    emails[email_count].timestamp = time(NULL);

    email_count++;
}

void list_emails() {
    if (email_count == 0) {
        printf("No emails found.\n");
        return;
    }

    printf("Email Subject\tTimestamp\n");
    for (int i = 0; i < email_count; i++) {
        printf("%s\t%s\n", emails[i].subject, ctime(&emails[i].timestamp));
    }
}

int main() {
    char input[1000];

    while (1) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "add") == 0) {
            char subject[SUBJECT_LENGTH];
            char body[BODY_LENGTH];

            printf("Enter email subject: ");
            fgets(subject, sizeof(subject), stdin);

            printf("Enter email body: ");
            fgets(body, sizeof(body), stdin);

            add_email(subject, body);
        } else if (strcmp(input, "list") == 0) {
            list_emails();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}