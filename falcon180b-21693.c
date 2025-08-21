//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} email;

contact contacts[100];
int num_contacts = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

int find_contact(char* email) {
    int i;
    for(i = 0; i < num_contacts; i++) {
        if(strcmp(contacts[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_email(char* subject, char* message, int recipient) {
    email email_to_send;
    strcpy(email_to_send.subject, subject);
    strcpy(email_to_send.message, message);
    printf("Sending email to %s with subject %s and message:\n%s\n", contacts[recipient].name, email_to_send.subject, email_to_send.message);
}

void send_emails() {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter subject: ");
    scanf("%s", subject);
    printf("Enter message: ");
    scanf("%s", message);
    int i;
    for(i = 0; i < num_contacts; i++) {
        send_email(subject, message, i);
    }
}

int main() {
    int choice;
    while(1) {
        printf("1. Add contact\n2. Send email\n3. Exit\n");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                char name[MAX_NAME_LENGTH];
                char email[MAX_EMAIL_LENGTH];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_contact(name, email);
                break;
            case 2:
                send_emails();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}