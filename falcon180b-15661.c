//Falcon-180B DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 80
#define MAX_FROM_LENGTH 80
#define MAX_TO_LENGTH 80
#define MAX_BODY_LENGTH 4096

typedef struct {
    char subject[MAX_SUBJECT_LENGTH + 1];
    char from[MAX_FROM_LENGTH + 1];
    char to[MAX_TO_LENGTH + 1];
    char body[MAX_BODY_LENGTH + 1];
} Email;

void read_email(Email* email) {
    printf("Subject: ");
    fgets(email->subject, sizeof(email->subject), stdin);
    email->subject[strcspn(email->subject, "\r\n")] = '\0';

    printf("From: ");
    fgets(email->from, sizeof(email->from), stdin);
    email->from[strcspn(email->from, "\r\n")] = '\0';

    printf("To: ");
    fgets(email->to, sizeof(email->to), stdin);
    email->to[strcspn(email->to, "\r\n")] = '\0';

    printf("Body: ");
    fgets(email->body, sizeof(email->body), stdin);
    email->body[strcspn(email->body, "\r\n")] = '\0';
}

void print_email(Email* email) {
    printf("Subject: %s\n", email->subject);
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Body: %s\n", email->body);
}

int main() {
    Email email;
    char choice;

    do {
        printf("Email Client\n");
        printf("1. Compose Email\n");
        printf("2. Read Email\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("Compose Email\n");
                read_email(&email);
                break;
            case '2':
                printf("Read Email\n");
                print_email(&email);
                break;
            case '3':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '3');

    return 0;
}