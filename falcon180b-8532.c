//Falcon-180B DATASET v1.0 Category: Email Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
    time_t timestamp;
} email;

int num_emails = 0;
email emails[MAX_EMAILS];

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }

    email new_email;
    strcpy(new_email.subject, subject);
    strcpy(new_email.body, body);
    new_email.timestamp = time(NULL);

    emails[num_emails] = new_email;
    num_emails++;
}

void print_emails() {
    printf("Subject\tTimestamp\tBody\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].subject, ctime(&emails[i].timestamp), emails[i].body);
    }
}

void sort_emails() {
    for (int i = 0; i < num_emails - 1; i++) {
        for (int j = i + 1; j < num_emails; j++) {
            if (strcmp(emails[i].subject, emails[j].subject) > 0) {
                email temp = emails[i];
                emails[i] = emails[j];
                emails[j] = temp;
            }
        }
    }
}

int main() {
    add_email("Test Email", "Hello, World!");
    add_email("Another Test", "How are you doing?");
    sort_emails();
    print_emails();

    return 0;
}