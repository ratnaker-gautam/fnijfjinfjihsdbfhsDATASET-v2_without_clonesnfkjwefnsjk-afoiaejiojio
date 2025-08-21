//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LEN 100

typedef struct {
    char email[MAX_EMAIL_LEN];
    int subscribed;
} Email;

Email emails[MAX_EMAILS];
int num_emails;

void add_email(char* email) {
    int i;
    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            return;
        }
    }
    strcpy(emails[num_emails].email, email);
    emails[num_emails].subscribed = 1;
    num_emails++;
}

void remove_email(char* email) {
    int i;
    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            memmove(&emails[i], &emails[i+1], sizeof(Email) * (num_emails - i - 1));
            num_emails--;
            return;
        }
    }
}

void send_email(char* subject, char* body) {
    int i;
    for (i = 0; i < num_emails; i++) {
        if (emails[i].subscribed) {
            printf("Sending email to %s...\n", emails[i].email);
        }
    }
}

int main() {
    add_email("john@example.com");
    add_email("jane@example.com");
    send_email("Test email", "This is a test email. ");
    remove_email("john@example.com");
    send_email("Another test email", "This is another test email. ");
    return 0;
}