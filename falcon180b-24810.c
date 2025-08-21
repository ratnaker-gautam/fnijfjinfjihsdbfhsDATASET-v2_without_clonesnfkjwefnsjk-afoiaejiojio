//Falcon-180B DATASET v1.0 Category: Email Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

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

void add_email(char *subject, char *body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email limit reached\n");
        return;
    }

    strncpy(emails[num_emails].subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(emails[num_emails].body, body, MAX_BODY_LENGTH);

    time_t now = time(NULL);
    emails[num_emails].timestamp = now;

    num_emails++;

    printf("Email added successfully\n");
}

void list_emails() {
    printf("Email list:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%d. %s\n", i + 1, emails[i].subject);
    }
}

void read_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Invalid email index\n");
        return;
    }

    printf("Subject: %s\n", emails[index].subject);
    printf("Body:\n%s\n", emails[index].body);
    printf("Timestamp: %s\n", ctime(&emails[index].timestamp));
}

int main() {
    add_email("Test email", "This is a test email");
    add_email("Another email", "This is another email");

    list_emails();

    read_email(0);

    return 0;
}