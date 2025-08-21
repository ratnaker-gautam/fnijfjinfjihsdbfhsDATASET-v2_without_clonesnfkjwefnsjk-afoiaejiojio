//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_MESSAGE_LEN 1000
#define MAX_RECIPIENTS 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} recipient;

typedef struct {
    char from[MAX_EMAIL_LEN];
    char to[MAX_RECIPIENTS][MAX_EMAIL_LEN];
    int num_recipients;
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
} email;

void add_recipient(recipient* recipient_list, int num_recipients, char* name, char* email) {
    strncpy(recipient_list[num_recipients].name, name, MAX_NAME_LEN);
    strncpy(recipient_list[num_recipients].email, email, MAX_EMAIL_LEN);
    num_recipients++;
}

void send_email(email* email_list, int num_emails) {
    for (int i = 0; i < num_emails; i++) {
        printf("Sending email from %s to ", email_list[i].from);
        for (int j = 0; j < email_list[i].num_recipients; j++) {
            printf("%s ", email_list[i].to[j]);
        }
        printf(" with subject: %s\n", email_list[i].subject);
        printf("Message:\n%s\n", email_list[i].message);
    }
}

int main() {
    recipient recipients[MAX_RECIPIENTS];
    email emails[MAX_EMAIL_LEN];

    recipient john = {"John", "john@example.com"};
    recipient jane = {"Jane", "jane@example.com"};

    add_recipient(recipients, 0, "John", "john@example.com");
    add_recipient(recipients, 1, "Jane", "jane@example.com");

    email e1 = {"sender@example.com", {"john@example.com", "jane@example.com"}, 2, "Test Email", "This is a test email."};
    email e2 = {"sender@example.com", {"john@example.com"}, 1, "Another Test Email", "This is another test email."};

    send_email(emails, 2);

    return 0;
}