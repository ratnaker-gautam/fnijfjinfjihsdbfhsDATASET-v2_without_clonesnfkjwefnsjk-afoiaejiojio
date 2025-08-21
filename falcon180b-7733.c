//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAILS_PER_PERSON 10
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char emails[MAX_EMAILS_PER_PERSON][MAX_NAME_LENGTH];
    int num_emails;
} Person;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    int num_recipients;
    Person recipients[MAX_EMAILS_PER_PERSON];
} Email;

void add_person(Person* person, char* name, char* email) {
    strcpy(person->name, name);
    strcpy(person->emails[person->num_emails], email);
    person->num_emails++;
}

void add_email_recipient(Email* email, char* name, char* email_address) {
    strcpy(email->recipients[email->num_recipients].name, name);
    strcpy(email->recipients[email->num_recipients].emails[0], email_address);
    email->num_recipients++;
}

void send_email(Email* email) {
    printf("Sending email to %s about %s\n", email->recipients[0].name, email->subject);
    for (int i = 1; i < email->num_recipients; i++) {
        printf("Also sending email to %s\n", email->recipients[i].name);
    }
}

int main() {
    Person person1;
    strcpy(person1.name, "John Doe");
    add_person(&person1, "johndoe@example.com", "johndoe_work@example.com");

    Person person2;
    strcpy(person2.name, "Jane Smith");
    add_person(&person2, "janesmith@example.com", "janesmith_personal@example.com");

    Email email1;
    strcpy(email1.subject, "Meeting Reminder");
    strcpy(email1.message, "Don't forget about the meeting tomorrow at 10 AM.");
    add_email_recipient(&email1, "John Doe", "johndoe@example.com");
    add_email_recipient(&email1, "Jane Smith", "janesmith@example.com");

    Email email2;
    strcpy(email2.subject, "Project Update");
    strcpy(email2.message, "The project deadline has been extended by one week.");
    add_email_recipient(&email2, "John Doe", "johndoe@example.com");

    send_email(&email1);
    send_email(&email2);

    return 0;
}