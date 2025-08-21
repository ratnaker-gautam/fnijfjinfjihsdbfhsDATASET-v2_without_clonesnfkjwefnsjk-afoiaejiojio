//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: standalone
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
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    Contact sender;
} Email;

Contact contacts[100];
int num_contacts = 0;

Email emails[100];
int num_emails = 0;

void add_contact(char* name, char* email) {
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].email, email);
    num_contacts++;
}

int find_contact_index(char* email) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void send_email(char* subject, char* message, char* sender_email) {
    int sender_index = find_contact_index(sender_email);
    if (sender_index == -1) {
        printf("Invalid sender email\n");
        return;
    }
    Email* new_email = &emails[num_emails];
    strcpy(new_email->subject, subject);
    strcpy(new_email->message, message);
    strcpy(new_email->sender.name, contacts[sender_index].name);
    strcpy(new_email->sender.email, sender_email);
    num_emails++;
}

void print_contacts() {
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s (%s)\n", contacts[i].name, contacts[i].email);
    }
}

void print_emails() {
    printf("\nEmails:\n");
    for (int i = 0; i < num_emails; i++) {
        printf("From: %s\nSubject: %s\nMessage:\n%s\n\n", emails[i].sender.name, emails[i].subject, emails[i].message);
    }
}

int main() {
    add_contact("John Doe", "john.doe@example.com");
    add_contact("Jane Smith", "jane.smith@example.com");
    send_email("Test Email", "Hello, World!", "john.doe@example.com");
    send_email("Another Test Email", "How are you?", "jane.smith@example.com");
    print_contacts();
    print_emails();
    return 0;
}