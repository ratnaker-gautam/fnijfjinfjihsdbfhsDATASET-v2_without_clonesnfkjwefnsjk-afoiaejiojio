//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECTS 1000
#define MAX_MESSAGES 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char message[MAX_MESSAGES];
    contact sender;
} message;

contact contacts[1000];
message messages[10000];
int num_contacts = 0;
int num_messages = 0;

void add_contact() {
    printf("Enter name: ");
    scanf("%s", contacts[num_contacts].name);
    printf("Enter email: ");
    scanf("%s", contacts[num_contacts].email);
    num_contacts++;
}

void send_message() {
    printf("Enter subject: ");
    scanf("%s", messages[num_messages].subject);
    printf("Enter message: ");
    scanf("%s", messages[num_messages].message);
    strcpy(messages[num_messages].sender.name, contacts[0].name);
    strcpy(messages[num_messages].sender.email, contacts[0].email);
    num_messages++;
}

void print_contacts() {
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

void print_messages() {
    printf("Messages:\n");
    for (int i = 0; i < num_messages; i++) {
        printf("From: %s (%s)\nSubject: %s\nMessage:\n%s\n", messages[i].sender.name, messages[i].sender.email, messages[i].subject, messages[i].message);
    }
}

int main() {
    printf("Welcome to the mailing list manager!\n");
    while (1) {
        printf("\nOptions:\n1. Add contact\n2. Send message\n3. Print contacts\n4. Print messages\n5. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                send_message();
                break;
            case 3:
                print_contacts();
                break;
            case 4:
                print_messages();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }
    return 0;
}