//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    Contact from;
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

void send_email(char* subject, char* message, Contact from) {
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].message, message);
    strcpy(emails[num_emails].from.name, from.name);
    strcpy(emails[num_emails].from.email, from.email);
    num_emails++;
}

void print_contacts() {
    printf("Name\tEmail\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t%s\n", contacts[i].name, contacts[i].email);
    }
}

void print_emails() {
    printf("From\tSubject\tMessage\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%s\t%s\t%s\n", emails[i].from.name, emails[i].subject, emails[i].message);
    }
}

int main() {
    add_contact("John Doe", "johndoe@example.com");
    add_contact("Jane Smith", "janesmith@example.com");
    send_email("Hello", "How are you?", (Contact) {"John Doe", "johndoe@example.com"});
    send_email("Hi", "What's up?", (Contact) {"Jane Smith", "janesmith@example.com"});
    print_contacts();
    print_emails();
    return 0;
}