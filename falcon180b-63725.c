//Falcon-180B DATASET v1.0 Category: Email Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 10000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

int num_emails = 0;
Email emails[MAX_EMAILS];

void add_email() {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Cannot add more emails.\n");
        return;
    }

    printf("Enter email subject: ");
    scanf("%s", emails[num_emails].subject);

    printf("Enter email body: ");
    fgets(emails[num_emails].body, MAX_BODY_LENGTH, stdin);
    emails[num_emails].body[strcspn(emails[num_emails].body, "\n")] = '\0';

    num_emails++;
}

void send_email(int index) {
    printf("Sending email %d...\n", index + 1);
}

void delete_email(int index) {
    if (index >= num_emails || index < 0) {
        printf("Error: Invalid email index.\n");
        return;
    }

    num_emails--;
    for (int i = index; i < num_emails; i++) {
        emails[i] = emails[i + 1];
    }
}

void view_emails() {
    printf("Viewing emails...\n");
    for (int i = 0; i < num_emails; i++) {
        printf("Email %d:\n", i + 1);
        printf("Subject: %s\n", emails[i].subject);
        printf("Body: %s\n\n", emails[i].body);
    }
}

int main() {
    printf("Welcome to the Post-Apocalyptic Email Client!\n");

    while (1) {
        printf("\nOptions:\n");
        printf("1. Add email\n");
        printf("2. Send email\n");
        printf("3. Delete email\n");
        printf("4. View emails\n");
        printf("5. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_email();
                break;
            case 2:
                printf("Enter email index: ");
                int index;
                scanf("%d", &index);
                send_email(index - 1);
                break;
            case 3:
                printf("Enter email index: ");
                int index_to_delete;
                scanf("%d", &index_to_delete);
                delete_email(index_to_delete - 1);
                break;
            case 4:
                view_emails();
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}