//Falcon-180B DATASET v1.0 Category: Email Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_RECIPIENTS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char name[MAX_RECIPIENTS];
    char email[MAX_RECIPIENTS];
} Recipient;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    Recipient recipients[MAX_RECIPIENTS];
    int num_recipients;
} Email;

void add_recipient(Email *email) {
    printf("Enter recipient name: ");
    scanf("%s", email->recipients[email->num_recipients].name);
    printf("Enter recipient email: ");
    scanf("%s", email->recipients[email->num_recipients].email);
    email->num_recipients++;
}

Email create_email() {
    Email email;
    email.num_recipients = 0;
    return email;
}

void send_email(Email email) {
    time_t now = time(NULL);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));

    printf("Sending email...\n");
    printf("To: ");
    for (int i = 0; i < email.num_recipients; i++) {
        printf("%s <%s> ", email.recipients[i].name, email.recipients[i].email);
        if (i!= email.num_recipients - 1) {
            printf(", ");
        }
    }
    printf("\n");
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
}

int main() {
    Email email = create_email();

    printf("Enter email subject: ");
    scanf("%s", email.subject);

    printf("Enter email body:\n");
    fgets(email.body, MAX_BODY_LENGTH, stdin);

    int num_recipients;
    printf("Enter number of recipients: ");
    scanf("%d", &num_recipients);

    for (int i = 0; i < num_recipients; i++) {
        add_recipient(&email);
    }

    send_email(email);

    return 0;
}