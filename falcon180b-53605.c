//Falcon-180B DATASET v1.0 Category: Email Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_RECIPIENTS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_EMAIL_LENGTH 10000

typedef struct Email {
    char sender[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_EMAIL_LENGTH];
    time_t timestamp;
} Email;

typedef struct Recipient {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Recipient;

Email emails[MAX_EMAILS];
int num_emails = 0;

Recipient recipients[MAX_RECIPIENTS];
int num_recipients = 0;

void add_email(char* sender, char* subject, char* body) {
    strcpy(emails[num_emails].sender, sender);
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
}

void add_recipient(char* name, char* email) {
    strcpy(recipients[num_recipients].name, name);
    strcpy(recipients[num_recipients].email, email);
    num_recipients++;
}

void send_email(int email_index, char* recipient_email) {
    printf("Sending email from %s to %s...\n", emails[email_index].sender, recipient_email);
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Add some test emails and recipients
    add_email("john@example.com", "Test Email 1", "Hello World!");
    add_email("jane@example.com", "Test Email 2", "How are you?");
    add_recipient("John Doe", "john@example.com");
    add_recipient("Jane Smith", "jane@example.com");

    // Send emails to all recipients
    for (int i = 0; i < num_emails; i++) {
        for (int j = 0; j < num_recipients; j++) {
            send_email(i, recipients[j].email);
        }
    }

    return 0;
}