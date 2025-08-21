//Falcon-180B DATASET v1.0 Category: Email Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 50
#define MAX_BODY_LENGTH 1000

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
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

void list_emails() {
    if (num_emails == 0) {
        printf("No emails in inbox.\n");
        return;
    }

    printf("Inbox:\n");
    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        printf("%d. %s\n%s\n", i+1, email.subject, email.body);
    }
}

void search_emails(char* query) {
    if (num_emails == 0) {
        printf("No emails in inbox.\n");
        return;
    }

    printf("Searching for '%s'...\n", query);
    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        if (strstr(email.subject, query) || strstr(email.body, query)) {
            printf("%d. %s\n%s\n", i+1, email.subject, email.body);
        }
    }
}

int main() {
    add_email("Welcome to the Future!", "Thank you for using our state-of-the-art email client. This program is designed to provide you with a seamless and efficient emailing experience. With its advanced features and user-friendly interface, managing your emails has never been easier. So sit back, relax, and let us take care of the rest.");
    add_email("Important Update", "We are excited to announce that our latest software update is now available for download. This update includes several new features and improvements, such as enhanced security measures, faster performance, and a sleek new design. To download the update, simply click on the link below and follow the instructions provided.");
    add_email("Reminder: Meeting Tomorrow", "Just a friendly reminder that we have a team meeting scheduled for tomorrow at 10 AM. Please make sure to review the agenda beforehand and come prepared with any questions or updates you may have. Looking forward to seeing everyone there!");

    list_emails();
    search_emails("update");

    return 0;
}