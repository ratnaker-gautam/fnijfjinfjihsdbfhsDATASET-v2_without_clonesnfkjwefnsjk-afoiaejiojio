//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LEN 100

typedef struct {
    char email[MAX_EMAIL_LEN];
    char status; // 'S' for subscribed, 'U' for unsubscribed
} email_entry;

email_entry emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char *email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email list is full.\n");
        return;
    }

    strcpy(emails[num_emails].email, email);
    emails[num_emails].status = 'S';
    num_emails++;

    printf("Email %s added to the list.\n", email);
}

void remove_email(char *email) {
    int i;

    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            break;
        }
    }

    if (i == num_emails) {
        printf("Error: Email %s not found in the list.\n", email);
        return;
    }

    emails[i] = emails[num_emails - 1];
    num_emails--;

    printf("Email %s removed from the list.\n", email);
}

void unsubscribe_email(char *email) {
    int i;

    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            break;
        }
    }

    if (i == num_emails) {
        printf("Error: Email %s not found in the list.\n", email);
        return;
    }

    emails[i].status = 'U';

    printf("Email %s unsubscribed from the list.\n", email);
}

void subscribe_email(char *email) {
    int i;

    for (i = 0; i < num_emails; i++) {
        if (strcmp(emails[i].email, email) == 0) {
            break;
        }
    }

    if (i == num_emails) {
        printf("Error: Email %s not found in the list.\n", email);
        return;
    }

    emails[i].status = 'S';

    printf("Email %s subscribed to the list.\n", email);
}

void print_list() {
    int i;

    printf("Email List:\n");

    for (i = 0; i < num_emails; i++) {
        printf("%s (%c)\n", emails[i].email, emails[i].status);
    }
}

int main() {
    char input[100];
    char email[MAX_EMAIL_LEN];

    printf("Welcome to the Super Secret Super Fun Email List Manager!\n");

    while (1) {
        printf("What do you want to do?\n");
        printf("1. Add an email to the list\n");
        printf("2. Remove an email from the list\n");
        printf("3. Unsubscribe an email from the list\n");
        printf("4. Subscribe an email to the list\n");
        printf("5. Print the list\n");
        printf("6. Quit\n");

        fgets(input, sizeof(input), stdin);

        switch (input[0]) {
            case '1':
                printf("Enter the email address: ");
                fgets(email, sizeof(email), stdin);
                add_email(email);
                break;
            case '2':
                printf("Enter the email address: ");
                fgets(email, sizeof(email), stdin);
                remove_email(email);
                break;
            case '3':
                printf("Enter the email address: ");
                fgets(email, sizeof(email), stdin);
                unsubscribe_email(email);
                break;
            case '4':
                printf("Enter the email address: ");
                fgets(email, sizeof(email), stdin);
                subscribe_email(email);
                break;
            case '5':
                print_list();
                break;
            case '6':
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}