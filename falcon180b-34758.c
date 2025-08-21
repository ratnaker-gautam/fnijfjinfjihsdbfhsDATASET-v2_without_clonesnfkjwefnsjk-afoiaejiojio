//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char address[MAX_SUBJECT_LENGTH];
} Recipient;

Email createEmail(char* subject, char* body) {
    Email email;
    strncpy(email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(email.body, body, MAX_BODY_LENGTH);
    email.timestamp = time(NULL);
    return email;
}

Recipient createRecipient(char* name, char* address) {
    Recipient recipient;
    strncpy(recipient.name, name, MAX_SUBJECT_LENGTH);
    strncpy(recipient.address, address, MAX_SUBJECT_LENGTH);
    return recipient;
}

void sendEmail(Email email, Recipient* recipients, int numRecipients) {
    printf("Sending email:\n");
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
    printf("Recipients:\n");
    for (int i = 0; i < numRecipients; i++) {
        printf("  %s <%s>\n", recipients[i].name, recipients[i].address);
    }
}

int main() {
    Email email = createEmail("Test Email", "Hello, world!");
    Recipient recipients[MAX_RECIPIENTS];
    int numRecipients = 0;

    recipients[numRecipients++] = createRecipient("John Doe", "john.doe@example.com");
    recipients[numRecipients++] = createRecipient("Jane Smith", "jane.smith@example.com");

    sendEmail(email, recipients, numRecipients);

    return 0;
}