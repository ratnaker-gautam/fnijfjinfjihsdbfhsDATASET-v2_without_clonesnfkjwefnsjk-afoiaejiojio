//Falcon-180B DATASET v1.0 Category: Email Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_EMAILS 100

typedef struct email {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(const char* subject, const char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Sorry, the email box is full!\n");
        return;
    }

    Email new_email;
    strncpy(new_email.subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(new_email.body, body, MAX_BODY_LENGTH);
    new_email.timestamp = time(NULL);

    emails[num_emails++] = new_email;
    printf("New email added successfully!\n");
}

void list_emails() {
    if (num_emails == 0) {
        printf("No emails in the box.\n");
        return;
    }

    printf("Email list:\n");
    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        printf("[%d] %s\n", i+1, email.subject);
    }
}

void read_email(int index) {
    if (index < 1 || index > num_emails) {
        printf("Invalid email index.\n");
        return;
    }

    Email email = emails[index-1];
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s\n", email.body);
}

int main() {
    srand(time(NULL));

    add_email("Hello, World!", "This is a test email.");
    add_email("Important Message", "Please read this carefully.");

    list_emails();

    int choice;
    do {
        printf("\nWhat would you like to do?\n");
        printf("1. List emails\n");
        printf("2. Read email\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                list_emails();
                break;
            case 2:
                printf("Enter email index: ");
                int index;
                scanf("%d", &index);
                read_email(index);
                break;
            case 3:
                printf("Thank you for using the email client!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}