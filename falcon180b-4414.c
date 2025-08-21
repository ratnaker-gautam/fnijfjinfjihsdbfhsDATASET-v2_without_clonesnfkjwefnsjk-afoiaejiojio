//Falcon-180B DATASET v1.0 Category: Email Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[100];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= 100) {
        printf("Error: Email inbox is full.\n");
        return;
    }

    Email email;
    strcpy(email.subject, subject);
    strcpy(email.body, body);
    email.timestamp = time(NULL);

    emails[num_emails++] = email;

    printf("Email added to inbox.\n");
}

void read_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }

    Email email = emails[index];

    printf("Subject: %s\n", email.subject);
    printf("Body: %s\n", email.body);
    printf("Timestamp: %s\n", ctime(&email.timestamp));
}

void delete_email(int index) {
    if (index < 0 || index >= num_emails) {
        printf("Error: Invalid email index.\n");
        return;
    }

    num_emails--;
    for (int i = index; i < num_emails; i++) {
        emails[i] = emails[i+1];
    }
}

int main() {
    add_email("Welcome to Visionary Email Client", "Thank you for choosing our email client. We hope you enjoy using it. If you have any questions or feedback, please don't hesitate to contact us.");
    add_email("New Features Added", "We are excited to announce that we have added several new features to our email client, including improved search functionality and a more intuitive user interface. We hope these changes will make your experience even better.");

    read_email(0);
    read_email(1);

    delete_email(0);

    read_email(0);
    read_email(1);

    return 0;
}