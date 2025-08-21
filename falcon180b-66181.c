//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_NAME 50
#define MAX_SUBJECT 100
#define MAX_MESSAGE 1000

typedef struct {
    char name[MAX_NAME];
    char email[MAX_EMAILS];
} contact;

typedef struct {
    char subject[MAX_SUBJECT];
    char message[MAX_MESSAGE];
    time_t timestamp;
} email;

void add_contact(contact *contacts, int num_contacts, char *name, char *email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            strcpy(contacts[i].name, name);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

void send_email(contact *contacts, int num_contacts, char *subject, char *message) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Sending email to %s (%s)\n", contacts[i].name, contacts[i].email);
        printf("Subject: %s\n", subject);
        printf("Message:\n%s\n", message);
    }
}

int main() {
    contact contacts[MAX_EMAILS];
    int num_contacts = 0;
    char input[MAX_MESSAGE];

    while (1) {
        printf("Enter command (add, send, quit): ");
        fgets(input, MAX_MESSAGE, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "add") == 0) {
            printf("Enter name: ");
            fgets(input, MAX_MESSAGE, stdin);
            input[strcspn(input, "\n")] = '\0';
            printf("Enter email: ");
            fgets(input, MAX_MESSAGE, stdin);
            input[strcspn(input, "\n")] = '\0';
            add_contact(contacts, num_contacts, input, input);
        } else if (strcmp(input, "send") == 0) {
            printf("Enter subject: ");
            fgets(input, MAX_MESSAGE, stdin);
            input[strcspn(input, "\n")] = '\0';
            printf("Enter message: ");
            fgets(input, MAX_MESSAGE, stdin);
            input[strcspn(input, "\n")] = '\0';
            send_email(contacts, num_contacts, input, input);
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}