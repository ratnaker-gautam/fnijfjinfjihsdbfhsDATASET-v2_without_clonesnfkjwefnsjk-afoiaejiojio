//Falcon-180B DATASET v1.0 Category: Email Client ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 50
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Sorry, inbox is full!\n");
        return;
    }
    strncpy(emails[num_emails].subject, subject, MAX_SUBJECT_LENGTH);
    strncpy(emails[num_emails].body, body, MAX_BODY_LENGTH);
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
    printf("Email added to inbox!\n");
}

void view_email(int index) {
    if (index >= num_emails || index < 0) {
        printf("Invalid email index!\n");
        return;
    }
    printf("Subject: %s\n", emails[index].subject);
    printf("Body: %s\n", emails[index].body);
    printf("Timestamp: %s\n\n", ctime(&emails[index].timestamp));
}

int main() {
    int choice;
    do {
        printf("1. Add email\n2. View email\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char subject[MAX_SUBJECT_LENGTH];
                char body[MAX_BODY_LENGTH];
                printf("Enter subject: ");
                scanf("%s", subject);
                printf("Enter body: ");
                scanf("%s", body);
                add_email(subject, body);
                break;
            case 2:
                printf("Enter email index: ");
                scanf("%d", &choice);
                view_email(choice-1);
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);
    return 0;
}